#!/usr/bin/env python3
"""
Fetch location data from countrystatecity.in API and store in SQLite database.

Usage:
    cd app
    python3 scripts/fetch_cities.py [output_path]

Strategy (2 API calls + hardcoded cities):
  1. GET /countries     → all countries
  2. GET /states        → all states/provinces with lat/lon
  3. Merge with hardcoded major cities (Surabaya, Bandung, etc.)
  4. Deduplicate by name+country
"""

import json
import os
import sqlite3
import ssl
import sys
import urllib.request
import urllib.error
import time

API_BASE = "https://api.countrystatecity.in/v1"
API_KEY = "65be9b79fccd360d2bd41806f0e4f7312baa2be0f63a7967dfcee0dd67ba19dd"

_ssl_ctx = ssl.create_default_context()

# Kota-kota penting yang tidak ada di data states
# (name, country_iso2, latitude, longitude)
EXTRA_CITIES = [
    # Indonesia — kota besar
    ("Jakarta", "ID", -6.2088, 106.8456),
    ("Surabaya", "ID", -7.2575, 112.7521),
    ("Bandung", "ID", -6.9175, 107.6191),
    ("Medan", "ID", 3.5952, 98.6722),
    ("Semarang", "ID", -6.9666, 110.4196),
    ("Makassar", "ID", -5.1477, 119.4327),
    ("Palembang", "ID", -2.9761, 104.7754),
    ("Yogyakarta", "ID", -7.7972, 110.3688),
    ("Denpasar", "ID", -8.6500, 115.2167),
    ("Malang", "ID", -7.9786, 112.6317),
    ("Balikpapan", "ID", -1.2379, 116.8529),
    ("Banjarmasin", "ID", -3.3186, 114.5944),
    ("Pontianak", "ID", -0.0263, 109.3425),
    ("Manado", "ID", 1.4748, 124.8421),
    ("Padang", "ID", -0.9471, 100.4172),
    ("Pekanbaru", "ID", 0.5071, 101.4478),
    ("Bandar Lampung", "ID", -5.3971, 105.2668),
    ("Mataram", "ID", -8.5833, 116.1167),
    ("Kupang", "ID", -10.1772, 123.6070),
    ("Ambon", "ID", -3.6954, 128.1814),
    ("Jayapura", "ID", -2.5916, 140.6690),
    ("Solo", "ID", -7.5755, 110.8243),
    ("Bogor", "ID", -6.5971, 106.8060),
    ("Depok", "ID", -6.4025, 106.7942),
    ("Tangerang", "ID", -6.1781, 106.6319),
    ("Bekasi", "ID", -6.2349, 106.9896),
    ("Cirebon", "ID", -6.7320, 108.5523),
    ("Tasikmalaya", "ID", -7.3274, 108.2208),
    ("Samarinda", "ID", -0.4948, 117.1436),
    ("Serang", "ID", -6.1103, 106.1504),
    ("Palu", "ID", -0.8917, 119.8707),
    ("Kendari", "ID", -3.9985, 122.5130),
    ("Bengkulu", "ID", -3.7928, 102.2608),
    ("Pangkal Pinang", "ID", -2.1286, 106.1169),
    ("Tanjung Pinang", "ID", 0.9188, 104.4467),
    ("Ternate", "ID", 0.7907, 127.3783),
    ("Sorong", "ID", -0.8617, 131.2503),
    # Saudi Arabia
    ("Makkah", "SA", 21.3891, 39.8579),
    ("Madinah", "SA", 24.5247, 39.5692),
    ("Jeddah", "SA", 21.4858, 39.1925),
    # Malaysia
    ("Kuala Lumpur", "MY", 3.1390, 101.6869),
    ("George Town", "MY", 5.4141, 100.3288),
    ("Johor Bahru", "MY", 1.4927, 103.7414),
    # Others
    ("Dubai", "AE", 25.2048, 55.2708),
    ("Doha", "QA", 25.2854, 51.5310),
    ("Singapore", "SG", 1.3521, 103.8198),
    ("Tokyo", "JP", 35.6762, 139.6503),
    ("London", "GB", 51.5074, -0.1278),
    ("New York", "US", 40.7128, -74.0060),
    ("Sydney", "AU", -33.8688, 151.2093),
    ("Paris", "FR", 48.8566, 2.3522),
    ("Berlin", "DE", 52.5200, 13.4050),
    ("Mumbai", "IN", 19.0760, 72.8777),
    ("Bangkok", "TH", 13.7563, 100.5018),
]


def api_get(endpoint):
    url = f"{API_BASE}{endpoint}"
    req = urllib.request.Request(url, headers={
        "X-CSCAPI-KEY": API_KEY,
        "User-Agent": "Adhan/1.0",
    })
    for attempt in range(3):
        try:
            with urllib.request.urlopen(req, timeout=60, context=_ssl_ctx) as resp:
                return json.loads(resp.read().decode())
        except urllib.error.HTTPError as e:
            if e.code == 429:
                time.sleep(3)
                continue
            raise
        except (urllib.error.URLError, TimeoutError):
            if attempt < 2:
                time.sleep(2)
    return []


def fetch_and_store(db_path):
    # === 1. Fetch countries (1 API call) ===
    print("[1/2] Fetching countries...")
    countries = api_get("/countries")
    if not countries:
        print("ERROR: gagal fetch countries")
        return
    print(f"  {len(countries)} countries")

    # === 2. Fetch all states (1 API call) ===
    print("[2/2] Fetching states...")
    states = api_get("/states")
    if not states:
        print("ERROR: gagal fetch states")
        return
    print(f"  {len(states)} states/provinces")

    # === Build & write database ===
    print("Writing database...")

    if os.path.exists(db_path):
        os.remove(db_path)

    conn = sqlite3.connect(db_path)
    conn.execute("PRAGMA synchronous=OFF")

    conn.executescript("""
        CREATE TABLE countries (
            id INTEGER PRIMARY KEY,
            name TEXT NOT NULL,
            iso2 TEXT NOT NULL UNIQUE
        );
        CREATE TABLE cities (
            id INTEGER PRIMARY KEY,
            name TEXT NOT NULL,
            country_id INTEGER NOT NULL REFERENCES countries(id),
            latitude REAL NOT NULL,
            longitude REAL NOT NULL
        );
    """)

    # Insert countries
    conn.executemany(
        "INSERT INTO countries (name, iso2) VALUES (?, ?)",
        [(c["name"], c["iso2"]) for c in countries],
    )
    conn.commit()

    # Build country_code → country_id map
    code_to_id = {}
    for row in conn.execute("SELECT id, iso2 FROM countries"):
        code_to_id[row[1]] = row[0]

    # Collect all locations, deduplicate by (name_lower, country_id)
    seen = set()
    city_rows = []

    def add_city(name, country_id, lat, lon):
        key = (name.lower(), country_id)
        if key in seen:
            return
        seen.add(key)
        city_rows.append((name, country_id, lat, lon))

    # First: add hardcoded cities (higher priority)
    for name, iso2, lat, lon in EXTRA_CITIES:
        cid = code_to_id.get(iso2)
        if cid:
            add_city(name, cid, lat, lon)

    # Then: add states from API
    for s in states:
        lat = s.get("latitude")
        lon = s.get("longitude")
        cc = s.get("country_code")
        name = s.get("name")
        if not lat or not lon or not cc or not name:
            continue
        cid = code_to_id.get(cc)
        if not cid:
            continue
        try:
            add_city(name, cid, float(lat), float(lon))
        except (ValueError, TypeError):
            continue

    conn.executemany(
        "INSERT INTO cities (name, country_id, latitude, longitude) VALUES (?, ?, ?, ?)",
        city_rows,
    )

    # Indexes setelah bulk insert
    conn.execute("CREATE INDEX idx_cities_country ON cities(country_id)")
    conn.execute("CREATE INDEX idx_cities_name ON cities(name)")
    conn.commit()
    conn.close()

    extra_count = sum(1 for n, iso, _, _ in EXTRA_CITIES if iso in code_to_id)
    countries_count = len(set(r[1] for r in city_rows))
    print(f"\nDone! {len(city_rows)} locations ({extra_count} cities + {len(city_rows) - extra_count} states)")
    print(f"  {countries_count} countries → {db_path}")


if __name__ == "__main__":
    db_path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(
        os.path.dirname(__file__), "..", "data", "cities.db"
    )
    fetch_and_store(db_path)
