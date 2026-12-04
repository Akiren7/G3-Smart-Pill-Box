"""
db.py - SQLite storage of the G3 Smart Pill Box dashboard.

Tables (README section 8.9):
    events(id, ts, type, compartment, late, hr, spo2, detail)
    alerts(id, ts, kind, compartment, detail, acknowledged)
    schedule(compartment, hour, minute)

ts is the PC time (unix seconds) when the line arrived from the station.
Compartments are stored 1..3, like in the JSON lines.
"""
import sqlite3
import threading
import time
from datetime import date, datetime, timedelta

SCHEMA = """
CREATE TABLE IF NOT EXISTS events (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    ts REAL NOT NULL,
    type TEXT NOT NULL,
    compartment INTEGER,
    late INTEGER,
    hr INTEGER,
    spo2 INTEGER,
    detail TEXT
);
CREATE TABLE IF NOT EXISTS alerts (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    ts REAL NOT NULL,
    kind TEXT NOT NULL,
    compartment INTEGER,
    detail TEXT,
    acknowledged INTEGER NOT NULL DEFAULT 0
);
CREATE TABLE IF NOT EXISTS schedule (
    compartment INTEGER PRIMARY KEY,
    hour INTEGER NOT NULL,
    minute INTEGER NOT NULL
);
"""


class Database:
    """Small thread-safe wrapper: the serial thread writes, Flask reads."""

    def __init__(self, path):
        self.lock = threading.Lock()
        self.conn = sqlite3.connect(path, check_same_thread=False)
        self.conn.row_factory = sqlite3.Row
        with self.lock:
            self.conn.executescript(SCHEMA)
            self.conn.commit()

    # ------------------------------------------------------------------ write
    def add_event(self, type_, compartment=None, late=None, hr=None, spo2=None, detail=None):
        with self.lock:
            cur = self.conn.execute(
                "INSERT INTO events (ts, type, compartment, late, hr, spo2, detail) VALUES (?,?,?,?,?,?,?)",
                (time.time(), type_, compartment, late, hr, spo2, detail))
            self.conn.commit()
            return cur.lastrowid

    def add_alert(self, kind, compartment=None, detail=None):
        with self.lock:
            self.conn.execute(
                "INSERT INTO alerts (ts, kind, compartment, detail) VALUES (?,?,?,?)",
                (time.time(), kind, compartment, detail))
            self.conn.commit()

    def acknowledge_alerts(self):
        with self.lock:
            self.conn.execute("UPDATE alerts SET acknowledged = 1 WHERE acknowledged = 0")
            self.conn.commit()

    def set_schedule(self, compartment, hour, minute):
        with self.lock:
            self.conn.execute(
                "INSERT INTO schedule (compartment, hour, minute) VALUES (?,?,?) "
                "ON CONFLICT(compartment) DO UPDATE SET hour = excluded.hour, minute = excluded.minute",
                (compartment, hour, minute))
            self.conn.commit()

    # ------------------------------------------------------------------- read
    def recent_events(self, limit=60):
        with self.lock:
            rows = self.conn.execute(
                "SELECT * FROM events ORDER BY id DESC LIMIT ?", (limit,)).fetchall()
        return [dict(r) for r in rows]

    def recent_alerts(self, limit=20):
        with self.lock:
            rows = self.conn.execute(
                "SELECT * FROM alerts ORDER BY id DESC LIMIT ?", (limit,)).fetchall()
        return [dict(r) for r in rows]

    def schedule(self):
        with self.lock:
            rows = self.conn.execute("SELECT * FROM schedule ORDER BY compartment").fetchall()
        return {r["compartment"]: "%02d:%02d" % (r["hour"], r["minute"]) for r in rows}

    def vitals_history(self, limit=20):
        """Last measurements (oldest first) for the chart."""
        with self.lock:
            rows = self.conn.execute(
                "SELECT ts, compartment, hr, spo2 FROM events "
                "WHERE type = 'VITALS' AND hr > 0 ORDER BY id DESC LIMIT ?", (limit,)).fetchall()
        return [dict(r) for r in reversed(rows)]

    def adherence(self, days=7):
        """Weekly adherence table: for every day and compartment taken / late / missed."""
        start = datetime.combine(date.today() - timedelta(days=days - 1), datetime.min.time())
        with self.lock:
            rows = self.conn.execute(
                "SELECT ts, type, compartment, late FROM events "
                "WHERE type IN ('DOSE_TAKEN', 'DOSE_MISSED') AND ts >= ? ORDER BY id",
                (start.timestamp(),)).fetchall()
        table = {}
        for r in rows:
            day = datetime.fromtimestamp(r["ts"]).date().isoformat()
            if r["type"] == "DOSE_MISSED":
                status = "missed"
            else:
                status = "late" if r["late"] else "taken"
            table.setdefault(day, {})[r["compartment"]] = status   # the last event of the day wins
        result = []
        for k in range(days):
            day = (date.today() - timedelta(days=k)).isoformat()
            cells = table.get(day, {})
            result.append({"date": day, "cells": [cells.get(c, "") for c in (1, 2, 3)]})
        return result
