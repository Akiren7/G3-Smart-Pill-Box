"""
app.py - G3 Smart Pill Box caregiver dashboard (Flask web server).

    python app.py --port COM5      # real Caregiver Station on COM5
    python app.py --sim            # simulated station, no hardware needed

Then open http://localhost:5000 in Chrome or Edge.

The page polls /api/state every second. Commands are sent with
POST /api/command and answered with the station's CMD_OK / CMD_ERR.
Voice messages are spoken by the browser (speechSynthesis), so no sound
files are needed.
"""
import argparse
import os
import re

from flask import Flask, jsonify, render_template, request

from db import Database
from serial_bridge import Bridge

HERE = os.path.dirname(os.path.abspath(__file__))
app = Flask(__name__)
bridge = None
db = None

# Only these commands may be sent from the page
ALLOWED = [
    re.compile(r"^CMD (DEMO|UNLOCK) [1-3]$"),
    re.compile(r"^CMD SCHED [1-3] ([01]\d|2[0-3]):[0-5]\d$"),
    re.compile(r"^CMD (STATUS|RESET)$"),
]


@app.route("/")
def index():
    return render_template("index.html")


@app.route("/api/state")
def api_state():
    return jsonify({
        "state": bridge.state,
        "events": db.recent_events(60),
        "alerts": db.recent_alerts(15),
        "vitals": db.vitals_history(20),
        "adherence": db.adherence(7),
    })


@app.route("/api/command", methods=["POST"])
def api_command():
    text = (request.get_json(silent=True) or {}).get("command", "").strip().upper()
    if not any(p.match(text) for p in ALLOWED):
        return jsonify({"type": "CMD_ERR", "reason": "command not allowed: " + text}), 400
    return jsonify(bridge.send_command(text))


@app.route("/api/sync_time", methods=["POST"])
def api_sync_time():
    return jsonify(bridge.sync_clock())


def main():
    global bridge, db
    parser = argparse.ArgumentParser(description="G3 Smart Pill Box dashboard")
    parser.add_argument("--port", help="serial port of the Caregiver Station, e.g. COM5")
    parser.add_argument("--sim", action="store_true", help="simulate the station (no hardware)")
    parser.add_argument("--http-port", type=int, default=5000, help="web server port (default 5000)")
    parser.add_argument("--db", default=os.path.join(HERE, "pillbox.db"), help="SQLite file")
    args = parser.parse_args()
    if not args.port and not args.sim:
        parser.error("give --port COMx (station) or --sim")

    db = Database(args.db)
    bridge = Bridge(db, port=args.port, sim=args.sim)
    bridge.start()
    print("Dashboard: http://localhost:%d   (station: %s)" % (args.http_port, bridge.port_name))
    app.run(host="127.0.0.1", port=args.http_port, debug=False, threaded=True)


if __name__ == "__main__":
    main()
