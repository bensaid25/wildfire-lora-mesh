"""Verifies, stores and correlates packets sent by the bridge over USB serial."""
import hashlib
import hmac
import json
import sqlite3
import struct
import sys
import time

FORMAT = ">BBHIBhHHBB8s"
TEMP_C, SMOKE, HUMIDITY_LOW = 50.0, 1800, 20.0
WINDOW_S = 180


def decode(raw, keys):
    """Return the reading as a dict, or None if it is malformed or forged."""
    if len(raw) != struct.calcsize(FORMAT):
        return None
    ver, kind, src, seq, ttl, temp, hum, smoke, flame, batt, tag = struct.unpack(FORMAT, raw)
    key = keys.get(src)
    if ver != 1 or key is None:
        return None
    expected = hmac.new(key, raw[:8] + raw[9:17], hashlib.sha256).digest()[:8]
    if not hmac.compare_digest(tag, expected):
        return None
    return {"source": src, "sequence": seq,
            "temperature": None if temp == -32768 else temp / 100,
            "humidity": None if hum == 65535 else hum / 100,
            "smoke": smoke, "flame": bool(flame)}


def indicators(r):
    found = set()
    if r["temperature"] is not None and r["temperature"] > TEMP_C:
        found.add("heat")
    if r["humidity"] is not None and r["humidity"] < HUMIDITY_LOW:
        found.add("dry")
    if r["smoke"] > SMOKE:
        found.add("smoke")
    if r["flame"]:
        found.add("flame")
    return found


def node_level(found):
    if {"flame", "smoke"} <= found:
        return 3
    return min(len(found), 2)


def alert_level(source, recent, neighbors, now):
    """0 normal, 1 watch, 2 warning, 3 fire. recent maps node -> (level, time)."""
    level = recent[source][0]
    if level == 2:
        for other in neighbors.get(source, []):
            other_level, seen = recent.get(other, (0, 0))
            if other_level >= 2 and now - seen <= WINDOW_S:
                return 3
    return level


def open_db(path):
    db = sqlite3.connect(path)
    db.execute("CREATE TABLE IF NOT EXISTS readings (time REAL, source INTEGER, "
               "sequence INTEGER, temperature REAL, humidity REAL, smoke INTEGER, "
               "flame INTEGER, level INTEGER, PRIMARY KEY (source, sequence))")
    return db


def main(port):
    import serial  # pyserial

    with open("keys.json") as f:
        config = json.load(f)
    keys = {int(k): bytes.fromhex(v) for k, v in config["keys"].items()}
    neighbors = {int(k): v for k, v in config["neighbors"].items()}
    db = open_db("readings.db")
    last_seq = dict(db.execute("SELECT source, MAX(sequence) FROM readings GROUP BY source"))
    recent, last_seen = {}, {}
    names = ["normal", "WATCH", "WARNING", "FIRE ALERT"]

    with serial.Serial(port, 115200, timeout=5) as link:
        while True:
            line = link.readline().decode(errors="ignore").strip()
            now = time.time()
            for node, seen in list(last_seen.items()):
                if now - seen > WINDOW_S:
                    print(f"node {node} is silent")
                    del last_seen[node]
            try:
                r = decode(bytes.fromhex(line), keys)
            except ValueError:
                continue
            # Rejects replays and copies arriving through several relays.
            if r is None or r["sequence"] <= last_seq.get(r["source"], 0):
                continue
            src = r["source"]
            last_seq[src], last_seen[src] = r["sequence"], now
            recent[src] = (node_level(indicators(r)), now)
            level = alert_level(src, recent, neighbors, now)
            db.execute("INSERT INTO readings VALUES (?,?,?,?,?,?,?,?)",
                       (now, src, r["sequence"], r["temperature"], r["humidity"],
                        r["smoke"], r["flame"], level))
            db.commit()
            print(f"node {src} #{r['sequence']}: {names[level]} {r}")


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "/dev/ttyUSB0")
