// G3 Smart Pill Box dashboard - polls /api/state, draws the page, speaks the
// voice messages of the pill box (Plan B: the PC speaks instead of a DFPlayer).
"use strict";

const NAMES = ["Morning", "Noon", "Evening"];
const NUMBER_WORDS = ["one", "two", "three"];
const STATE_LABEL = {
  LOCKED: "Locked", DUE: "Due", OPENED: "Lid open", MEASURING: "Measuring",
  TAKEN: "Taken", MISSED: "Missed", LATE_WINDOW: "Unlocked (late)", TAKEN_LATE: "Taken late",
};
const STATE_CLASS = {
  LOCKED: "neutral", DUE: "warning", OPENED: "warning", MEASURING: "warning",
  TAKEN: "good", MISSED: "critical", LATE_WINDOW: "warning", TAKEN_LATE: "good",
};
const HR_LIMITS = [50, 120];
const SPO2_LIMIT = 92;

let voiceOn = false;
let lastEventId = null;   // events with a higher id are new -> speak them

// --------------------------------------------------------------- helpers
const $ = (id) => document.getElementById(id);
function el(tag, attrs = {}, text) {
  const e = document.createElement(tag);
  for (const [k, v] of Object.entries(attrs)) e.setAttribute(k, v);
  if (text !== undefined) e.textContent = text;
  return e;
}
function svg(tag, attrs = {}) {
  const e = document.createElementNS("http://www.w3.org/2000/svg", tag);
  for (const [k, v] of Object.entries(attrs)) e.setAttribute(k, v);
  return e;
}
function clock(ts) {
  return new Date(ts * 1000).toLocaleTimeString("en-GB");
}
function toast(text) {
  const t = $("toast");
  t.textContent = text;
  t.hidden = false;
  clearTimeout(toast.timer);
  toast.timer = setTimeout(() => (t.hidden = true), 3000);
}

// ----------------------------------------------------------------- voice
function speak(text) {
  if (!voiceOn || !window.speechSynthesis) return;
  const u = new SpeechSynthesisUtterance(text);
  u.lang = "en-US";
  u.rate = 0.95;
  speechSynthesis.speak(u);
}

function voiceFor(ev) {
  const c = ev.compartment;
  switch (ev.type) {
    case "DOSE_DUE":
      return `It is time for your ${NAMES[c - 1].toLowerCase()} medicine, compartment ${NUMBER_WORDS[c - 1]}.`;
    case "STATE":
      if (ev.detail === "OPENED") return "Please place your finger on the sensor.";
      if (ev.detail === "LATE_WINDOW") return "Your caregiver unlocked your medicine. You can take it now.";
      return null;
    case "VITALS":
      return "Measurement complete. Thank you. Please close the lid.";
    case "DOSE_MISSED":
      return "You missed your medicine. Your caregiver has been notified.";
    case "ALERT":
      if (ev.detail === "VITAL") return "Warning. Abnormal vital signs. Your caregiver has been notified.";
      if (ev.detail === "TAMPER") return "This compartment is locked. It is not time yet.";
      return null;
    case "LINK":
      return ev.detail === "LOST" ? "Connection to the pill box lost." : null;
    default:
      return null;
  }
}

// -------------------------------------------------------------- commands
async function post(url, body) {
  try {
    const r = await fetch(url, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify(body || {}),
    });
    const reply = await r.json();
    toast(reply.type === "CMD_OK" ? "OK" : "Error: " + (reply.reason || "?"));
    poll();
  } catch (e) {
    toast("Dashboard server not reachable");
  }
}
const command = (text) => post("/api/command", { command: text });

// --------------------------------------------------------------- drawing
function drawHeader(s) {
  const conn = $("conn");
  if (s.connected) {
    conn.textContent = "Station: " + s.port;
    conn.className = "pill good";
  } else {
    conn.textContent = "Station not connected" + (s.error ? " - " + s.error : "");
    conn.className = "pill critical";
  }
  const link = $("link");
  const linkText = { OK: "Link OK", LOST: "LINK LOST", WAIT: "Waiting for patient unit" };
  link.textContent = linkText[s.link] || "Link: ?";
  link.className = "pill " + (s.link === "OK" ? "good" : s.link === "LOST" ? "critical" : "warning");
  const alarm = $("alarm");
  if (s.alarms) {
    alarm.textContent = s.muted ? "Alarm (muted)" : "Alarm active";
    alarm.className = "pill critical";
  } else {
    alarm.textContent = s.muted ? "Muted" : "No alarm";
    alarm.className = "pill neutral";
  }
}

function drawCompartments(s) {
  const box = $("compartments");
  if (!box.children.length) {           // build the three cards once
    for (let i = 0; i < 3; i++) {
      const card = el("div", { class: "card", id: "card" + i });
      const top = el("div", { class: "top" });
      const title = el("div");
      title.append(el("div", { class: "name" }, NAMES[i]), el("div", { class: "num" }, "Compartment " + (i + 1)));
      top.append(title, el("span", { class: "pill neutral", id: "state" + i }, "?"));
      const row1 = el("div", { class: "row" });
      const input = el("input", { type: "time", id: "time" + i });
      const save = el("button", {}, "Save time");
      save.onclick = () => command(`CMD SCHED ${i + 1} ${input.value}`);
      row1.append(el("span", {}, "Dose time"), input, save);
      const row2 = el("div", { class: "row" });
      const demo = el("button", {}, "Demo: due now");
      demo.onclick = () => command(`CMD DEMO ${i + 1}`);
      const unlock = el("button", { id: "unlock" + i }, "Remote unlock");
      unlock.onclick = () => command(`CMD UNLOCK ${i + 1}`);
      row2.append(demo, unlock);
      card.append(top, row1, row2, el("div", { class: "hint", id: "hint" + i }));
      box.append(card);
    }
  }
  for (let i = 0; i < 3; i++) {
    const name = s.state_names[i];
    const pill = $("state" + i);
    pill.textContent = STATE_LABEL[name] || name;
    pill.className = "pill " + (STATE_CLASS[name] || "neutral");
    const input = $("time" + i);
    if (document.activeElement !== input && s.sched[i]) input.value = s.sched[i];
    $("unlock" + i).disabled = name !== "MISSED";
    $("hint" + i).textContent = name === "MISSED" ? "Dose missed - remote unlock opens a late window."
      : name === "DUE" ? "Waiting for the patient to open the lid." : "";
  }
}

// Line chart of one measure. Single series -> no legend, the title names it.
function drawChart(target, points, key, yMin, yMax, intervals, limits) {
  const W = 360, H = 150, L = 34, R = 10, T = 10, B = 22;
  target.replaceChildren();
  const y = (v) => T + (H - T - B) * (1 - (v - yMin) / (yMax - yMin));
  // recessive grid with tick labels
  const step = (yMax - yMin) / intervals;
  for (let k = 0; k <= intervals; k++) {
    const v = yMin + k * step;
    target.append(svg("line", { class: "grid", x1: L, x2: W - R, y1: y(v), y2: y(v) }));
    const t = svg("text", { x: L - 6, y: y(v) + 4, "text-anchor": "end" });
    t.textContent = Math.round(v);
    target.append(t);
  }
  // alarm limits (dashed) with a label
  for (const lim of limits) {
    target.append(svg("line", { class: "limit", x1: L, x2: W - R, y1: y(lim), y2: y(lim) }));
    const t = svg("text", { x: W - R, y: y(lim) - 3, "text-anchor": "end" });
    t.textContent = "alarm " + lim;
    target.append(t);
  }
  if (!points.length) {
    const t = svg("text", { class: "empty", x: (L + W - R) / 2, y: H / 2, "text-anchor": "middle" });
    t.textContent = "No measurements yet";
    target.append(t);
    return;
  }
  const n = points.length;
  const x = (i) => (n === 1 ? (L + W - R) / 2 : L + 8 + (W - R - L - 16) * i / (n - 1));
  const clamp = (v) => Math.max(yMin, Math.min(yMax, v));
  if (n > 1) {
    const d = points.map((p, i) => `${i ? "L" : "M"}${x(i).toFixed(1)},${y(clamp(p[key])).toFixed(1)}`).join(" ");
    target.append(svg("path", { class: "line", d }));
  }
  points.forEach((p, i) => {
    const v = p[key];
    const bad = key === "hr" ? v < HR_LIMITS[0] || v > HR_LIMITS[1] : v < SPO2_LIMIT;
    target.append(svg("circle", { class: "dot" + (bad ? " alarm" : ""), cx: x(i), cy: y(clamp(v)), r: 4 }));
    const hit = svg("circle", { class: "hit", cx: x(i), cy: y(clamp(v)), r: 12 });
    hit.addEventListener("mousemove", (e) => {
      const tip = $("tooltip");
      tip.textContent = `${clock(p.ts)} - ${NAMES[p.compartment - 1] || ""}: ${v} ${key === "hr" ? "bpm" : "%"}`;
      tip.style.left = e.clientX + 12 + "px";
      tip.style.top = e.clientY + 12 + "px";
      tip.hidden = false;
    });
    hit.addEventListener("mouseleave", () => ($("tooltip").hidden = true));
    target.append(hit);
  });
  // direct label on the last point
  const last = points[n - 1];
  const t = svg("text", { x: Math.min(x(n - 1), W - R - 4), y: y(clamp(last[key])) - 9, "text-anchor": n === 1 ? "middle" : "end" });
  t.textContent = last[key];
  target.append(t);
}

function drawVitals(s, history) {
  const v = s.last_vitals || (history.length ? history[history.length - 1] : null);
  const hrBad = v && (v.hr < HR_LIMITS[0] || v.hr > HR_LIMITS[1]);
  const spBad = v && v.spo2 < SPO2_LIMIT;
  $("hrNow").textContent = v ? v.hr : "--";
  $("spNow").textContent = v ? v.spo2 : "--";
  $("hrNow").className = "big" + (hrBad ? " alarm" : "");
  $("spNow").className = "big" + (spBad ? " alarm" : "");
  $("vitalsNote").textContent = v
    ? `${NAMES[(v.comp || v.compartment) - 1] || ""} dose, ${clock(v.ts)}` + (hrBad || spBad ? " - outside safe limits" : "")
    : "";
  drawChart($("hrChart"), history, "hr", 40, 140, 5, HR_LIMITS);
  drawChart($("spChart"), history, "spo2", 84, 100, 4, [SPO2_LIMIT]);
}

function drawAlerts(alerts) {
  const ul = $("alerts");
  ul.replaceChildren();
  if (!alerts.length) { ul.append(el("li", {}, "No alerts")); return; }
  const label = { VITAL: "Abnormal vital signs", TAMPER: "Tamper", MISSED: "Missed dose", LINK_LOST: "Link lost" };
  for (const a of alerts) {
    const li = el("li", { class: a.acknowledged ? "done" : "" });
    li.append(
      el("span", { class: "when" }, clock(a.ts)),
      el("span", { class: "pill " + (a.acknowledged ? "neutral" : "critical") }, label[a.kind] || a.kind),
      el("span", {}, (a.compartment ? NAMES[a.compartment - 1] + " - " : "") + (a.detail || "") + (a.acknowledged ? " (ACK)" : "")));
    ul.append(li);
  }
}

function drawAdherence(rows) {
  const body = $("adherence");
  body.replaceChildren();
  const cls = { taken: "good", late: "warning", missed: "critical" };
  for (const r of rows) {
    const tr = el("tr");
    tr.append(el("td", {}, r.date));
    for (const c of r.cells) {
      const td = el("td");
      if (c) td.append(el("span", { class: "pill " + cls[c] }, c));
      else td.textContent = "-";
      tr.append(td);
    }
    body.append(tr);
  }
}

function eventDetails(e) {
  const parts = [];
  if (e.hr) parts.push(`HR ${e.hr} bpm, SpO2 ${e.spo2} %`);
  if (e.late) parts.push("late");
  if (e.detail) parts.push(e.detail);
  return parts.join(", ");
}

function drawEvents(events) {
  const body = $("events");
  body.replaceChildren();
  for (const e of events) {
    const tr = el("tr");
    tr.append(
      el("td", {}, clock(e.ts)),
      el("td", {}, e.type),
      el("td", {}, e.compartment ? NAMES[e.compartment - 1] : ""),
      el("td", {}, eventDetails(e)));
    body.append(tr);
  }
}

// ------------------------------------------------------------------ poll
async function poll() {
  try {
    const r = await fetch("/api/state");
    const data = await r.json();
    drawHeader(data.state);
    drawCompartments(data.state);
    drawVitals(data.state, data.vitals);
    drawAlerts(data.alerts);
    drawAdherence(data.adherence);
    drawEvents(data.events);

    // speak the new events (oldest first)
    const maxId = data.events.length ? data.events[0].id : 0;
    if (lastEventId !== null) {
      for (const e of [...data.events].reverse()) {
        if (e.id > lastEventId) {
          const text = voiceFor(e);
          if (text) speak(text);
        }
      }
    }
    lastEventId = Math.max(lastEventId || 0, maxId);
  } catch (e) {
    $("conn").textContent = "Dashboard server stopped";
    $("conn").className = "pill critical";
  }
}

// --------------------------------------------------------------- buttons
$("voiceBtn").onclick = () => {
  voiceOn = !voiceOn;                       // browsers allow speech only after a click
  $("voiceBtn").textContent = voiceOn ? "Voice on" : "Enable voice";
  $("voiceBtn").className = voiceOn ? "" : "primary";
  if (voiceOn) speak("Voice messages enabled.");
  else if (window.speechSynthesis) speechSynthesis.cancel();
};
$("syncBtn").onclick = () => post("/api/sync_time");
document.querySelectorAll("button[data-cmd]").forEach((b) => (b.onclick = () => command(b.dataset.cmd)));

poll();
setInterval(poll, 1000);
