"""
serial_bridge.py - Connection between the dashboard and the Caregiver Station.

A background thread reads the JSON lines that the station prints on USB
(115200 baud), keeps the latest status in memory and stores the events in
SQLite. Commands ("CMD DEMO 1" ...) are written to the same port and the
answer {"type":"CMD_OK"} / {"type":"CMD_ERR"} is returned to the web page.

FakeStation (--sim) imitates the station so the dashboard can be tried
without any hardware.
"""
import calendar
import json
import queue
import threading
import time

try:
    import serial  # pyserial
except ImportError:  # only needed with a real port
    serial = None

STATE_NAMES = ["LOCKED", "DUE", "OPENED", "MEASURING", "TAKEN", "MISSED", "LATE_WINDOW", "TAKEN_LATE"]
# Parse errors that can only come from characters lost on the USB line
# (the dashboard always sends valid commands) -> the command is sent again once.
RETRY_REASONS = ("line must start with CMD", "unknown command", "missing command")


def local_unix_time():
    """Local wall-clock time as unix seconds (what CMD TIME expects)."""
    return calendar.timegm(time.localtime())


class Bridge:
    def __init__(self, db, port=None, sim=False):
        self.db = db
        self.port_name = "SIMULATION" if sim else port
        self.sim = sim
        self.port = None
        self.write_lock = threading.Lock()
        self.cmd_lock = threading.Lock()       # one command at a time
        self.replies = queue.Queue()
        self.boot_event = threading.Event()
        self.state = {
            "connected": False,
            "port": self.port_name,
            "link": "WAIT",
            "states": [0, 0, 0],
            "state_names": ["LOCKED"] * 3,
            "sched": ["08:00", "13:00", "20:00"],
            "alarms": 0,
            "muted": 0,
            "last_line": None,
            "last_vitals": None,
            "error": None,
        }
        saved = db.schedule()
        for c, t in saved.items():
            if 1 <= c <= 3:
                self.state["sched"][c - 1] = t

    # ------------------------------------------------------------------ start
    def start(self):
        threading.Thread(target=self._run, daemon=True).start()
        threading.Thread(target=self._clock_sync_loop, daemon=True).start()

    def _open(self):
        if self.sim:
            return FakeStation()
        if serial is None:
            raise RuntimeError("pyserial is not installed: python -m pip install pyserial")
        return serial.Serial(self.port_name, 115200, timeout=0.2)

    def _run(self):
        while True:
            try:
                self.port = self._open()
                self.state["connected"] = True
                self.state["error"] = None
                threading.Thread(target=self._after_connect, daemon=True).start()
                buffer = b""
                while True:
                    data = self.port.read(256)
                    if not data:
                        continue
                    buffer += data
                    while b"\n" in buffer:
                        line, buffer = buffer.split(b"\n", 1)
                        self._handle_line(line.decode("utf-8", "replace").strip())
            except Exception as exc:  # port unplugged, wrong name, ...
                self.state["connected"] = False
                self.state["error"] = str(exc)
                try:
                    if self.port:
                        self.port.close()
                except Exception:
                    pass
                self.port = None
                time.sleep(2)  # try again

    def _after_connect(self):
        # Opening the port resets the Arduino: wait for its BOOT line, then
        # send the PC time and ask for the status.
        self.boot_event.wait(timeout=3.0)
        self.boot_event.clear()
        self.sync_clock()
        self.send_command("CMD STATUS")

    def _clock_sync_loop(self):
        while True:  # keep the software clocks of both units correct
            time.sleep(600)
            if self.state["connected"]:
                self.sync_clock()

    # --------------------------------------------------------------- commands
    def sync_clock(self):
        return self.send_command("CMD TIME %d" % local_unix_time())

    def send_command(self, text, timeout=2.0):
        """Send one command line and wait for CMD_OK / CMD_ERR."""
        if not self.port:
            return {"type": "CMD_ERR", "reason": "station not connected"}
        with self.cmd_lock:
            for attempt in range(2):
                while not self.replies.empty():
                    self.replies.get_nowait()
                with self.write_lock:
                    self.port.write((text + "\n").encode("ascii"))
                try:
                    reply = self.replies.get(timeout=timeout)
                except queue.Empty:
                    reply = {"type": "CMD_ERR", "reason": "no answer from the station"}
                if reply.get("type") == "CMD_ERR" and reply.get("reason") in RETRY_REASONS and attempt == 0:
                    continue
                break
        self.db.add_event("CMD", detail="%s -> %s" % (text, reply.get("reason", "OK")))
        return reply

    # ------------------------------------------------------------ JSON lines
    def _set_states(self, states):
        if isinstance(states, list) and len(states) == 3:
            self.state["states"] = states
            self.state["state_names"] = [STATE_NAMES[s] if 0 <= s < len(STATE_NAMES) else "?" for s in states]

    def _handle_line(self, line):
        if not line.startswith("{"):
            return  # not JSON (should not happen)
        try:
            msg = json.loads(line)
        except ValueError:
            return
        self.state["last_line"] = time.time()
        t = msg.get("type")
        comp = msg.get("comp")
        idx = comp - 1 if isinstance(comp, int) and 1 <= comp <= 3 else None

        if t in ("CMD_OK", "CMD_ERR"):
            self.replies.put(msg)
            if t == "CMD_ERR":
                self.db.add_event("CMD_ERR", detail=msg.get("reason"))
            return

        if t in ("HEARTBEAT", "STATUS"):
            self.state["link"] = msg.get("link", self.state["link"])
            self._set_states(msg.get("states"))
            self.state["alarms"] = msg.get("alarms", 0)
            self.state["muted"] = msg.get("muted", 0)
            for c in range(3):
                key = "sched%d" % (c + 1)
                if key in msg:
                    self.state["sched"][c] = msg[key]
            return

        if t == "BOOT":
            self.boot_event.set()
            self.state["link"] = "WAIT"
            self.db.add_event("BOOT", detail="station started")
            return

        if t == "LINK":
            status = msg.get("status")
            self.state["link"] = status
            self.db.add_event("LINK", detail=status)
            if status == "LOST":
                self.db.add_alert("LINK_LOST", detail="no message from the patient unit for 30 s")
            return

        if t == "SCHED" and idx is not None:
            self.state["sched"][idx] = msg.get("time", "")
            hh, mm = (int(x) for x in msg.get("time", "0:0").split(":"))
            self.db.set_schedule(comp, hh, mm)
            self.db.add_event("SCHED", comp, detail=msg.get("time"))
            return

        # Events that change the state of one compartment
        states = list(self.state["states"])
        if t == "DOSE_DUE" and idx is not None:
            states[idx] = 1
        elif t == "STATE" and idx is not None:
            states[idx] = msg.get("state", states[idx])
        elif t == "DOSE_TAKEN" and idx is not None:
            states[idx] = 7 if msg.get("late") else 4
        elif t == "DOSE_MISSED" and idx is not None:
            states[idx] = 5
            self.db.add_alert("MISSED", comp, "dose not taken in its time window")
        self._set_states(states)

        if t == "VITALS":
            self.state["last_vitals"] = {"comp": comp, "hr": msg.get("hr"), "spo2": msg.get("spo2"), "ts": time.time()}
        if t == "ALERT":
            kind = msg.get("kind")
            detail = "HR %s bpm, SpO2 %s %%" % (msg.get("hr"), msg.get("spo2")) if kind == "VITAL" else "locked lid opened"
            self.db.add_alert(kind, comp, detail)
        if t == "BUTTON" and msg.get("name") == "ACK":
            self.db.acknowledge_alerts()

        detail = msg.get("name") or msg.get("kind")
        if t == "BUTTON" and msg.get("name") == "MUTE":
            detail = "MUTE on" if msg.get("muted") else "MUTE off"
        self.db.add_event(t, comp, msg.get("late"), msg.get("hr"), msg.get("spo2"), detail)


class FakeStation:
    """Imitates the Caregiver Station for --sim (no hardware needed).

    DEMO 1 and 3: due -> opened -> measuring -> vitals -> taken
                  (compartment 3 gives an abnormal heart rate)
    DEMO 2:       due -> missed after 10 s; UNLOCK 2 -> late window -> taken late
    """

    def __init__(self):
        self.out = queue.Queue()
        self.states = [0, 0, 0]
        self.sched = ["08:00", "13:00", "20:00"]
        self.timers = []
        self.lock = threading.Lock()
        self._emit({"type": "BOOT", "unit": "STATION", "lcd": 39, "ts": 0})
        self._later(1.0, {"type": "LINK", "status": "OK"})
        threading.Thread(target=self._tick, daemon=True).start()

    # pyserial-like interface
    def read(self, n):
        try:
            return self.out.get(timeout=0.2)
        except queue.Empty:
            return b""

    def write(self, data):
        for line in data.decode().splitlines():
            self._command(line.strip().upper())

    def close(self):
        pass

    # internals
    def _emit(self, obj):
        self.out.put((json.dumps(obj, separators=(",", ":")) + "\n").encode())

    def _later(self, delay, obj, state=None):
        def fire():
            if state:
                self.states[state[0]] = state[1]
            self._emit(obj)
        t = threading.Timer(delay, fire)
        t.daemon = True
        t.start()

    def _tick(self):
        while True:
            time.sleep(5)
            self._emit({"type": "HEARTBEAT", "link": "OK", "states": self.states, "alarms": 0, "muted": 0, "ts": 0})

    def _intake(self, c, start, late=False, hr=78):
        comp = c + 1
        self._later(start + 3, {"type": "STATE", "comp": comp, "state": 2, "name": "OPENED"}, (c, 2))
        self._later(start + 5, {"type": "STATE", "comp": comp, "state": 3, "name": "MEASURING"}, (c, 3))
        self._later(start + 10, {"type": "VITALS", "comp": comp, "hr": hr, "spo2": 97})
        if hr > 120:
            self._later(start + 10.5, {"type": "ALERT", "kind": "VITAL", "comp": comp, "hr": hr, "spo2": 97})
        final = 7 if late else 4
        self._later(start + 14, {"type": "DOSE_TAKEN", "comp": comp, "late": int(late), "hr": hr, "spo2": 97}, (c, final))

    def _command(self, line):
        parts = line.split()
        if len(parts) < 2 or parts[0] != "CMD":
            self._emit({"type": "CMD_ERR", "reason": "line must start with CMD"})
            return
        name, args = parts[1], parts[2:]
        if name == "TIME" or name == "STATUS":
            if name == "STATUS":
                status = {"type": "STATUS", "link": "OK", "states": self.states, "alarms": 0, "muted": 0, "ts": 0}
                for i, t in enumerate(self.sched):
                    status["sched%d" % (i + 1)] = t
                self._emit(status)
            self._emit({"type": "CMD_OK"})
        elif name == "RESET":
            self.states = [0, 0, 0]
            self._emit({"type": "CMD_OK"})
        elif name in ("DEMO", "UNLOCK", "SCHED") and args and args[0] in ("1", "2", "3"):
            c = int(args[0]) - 1
            self._emit({"type": "CMD_OK"})
            if name == "SCHED" and len(args) > 1:
                self.sched[c] = args[1]
                self._later(0.2, {"type": "SCHED", "comp": c + 1, "time": args[1]})
            elif name == "DEMO":
                self._later(0.3, {"type": "DOSE_DUE", "comp": c + 1}, (c, 1))
                if c == 1:
                    self._later(10, {"type": "DOSE_MISSED", "comp": 2}, (1, 5))
                else:
                    self._intake(c, 0.3, hr=131 if c == 2 else 78)
            elif name == "UNLOCK":
                self._later(0.3, {"type": "STATE", "comp": c + 1, "state": 6, "name": "LATE_WINDOW"}, (c, 6))
                self._intake(c, 0.3, late=True)
        else:
            self._emit({"type": "CMD_ERR", "reason": "unknown command"})
