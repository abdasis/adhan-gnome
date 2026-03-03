#!/usr/bin/env python3
"""
Generate seed cities.db with major Indonesian cities and world capitals.
No API key needed — uses hardcoded data.
"""

import sqlite3
import os

DB_PATH = os.path.join(os.path.dirname(__file__), "..", "data", "cities.db")

COUNTRIES = [
    ("Indonesia", "ID"),
    ("Saudi Arabia", "SA"),
    ("Malaysia", "MY"),
    ("Turkey", "TR"),
    ("Egypt", "EG"),
    ("United Arab Emirates", "AE"),
    ("Pakistan", "PK"),
    ("India", "IN"),
    ("Bangladesh", "BD"),
    ("United States", "US"),
    ("United Kingdom", "GB"),
    ("Germany", "DE"),
    ("France", "FR"),
    ("Japan", "JP"),
    ("Australia", "AU"),
    ("Singapore", "SG"),
    ("Brunei", "BN"),
    ("Qatar", "QA"),
    ("Kuwait", "KW"),
    ("Morocco", "MA"),
    ("Iraq", "IQ"),
    ("Jordan", "JO"),
    ("Palestine", "PS"),
    ("Nigeria", "NG"),
    ("Thailand", "TH"),
]

# (city_name, country_iso2, latitude, longitude)
CITIES = [
    # Indonesia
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
    ("Jambi", "ID", -1.6101, 103.6131),
    ("Bandar Lampung", "ID", -5.3971, 105.2668),
    ("Mataram", "ID", -8.5833, 116.1167),
    ("Kupang", "ID", -10.1772, 123.6070),
    ("Ambon", "ID", -3.6954, 128.1814),
    ("Jayapura", "ID", -2.5916, 140.6690),
    ("Aceh", "ID", 5.5483, 95.3238),
    ("Solo", "ID", -7.5755, 110.8243),
    ("Bogor", "ID", -6.5971, 106.8060),
    ("Depok", "ID", -6.4025, 106.7942),
    ("Tangerang", "ID", -6.1781, 106.6319),
    ("Bekasi", "ID", -6.2349, 106.9896),
    ("Cirebon", "ID", -6.7320, 108.5523),
    ("Tasikmalaya", "ID", -7.3274, 108.2208),
    # Saudi Arabia
    ("Makkah", "SA", 21.3891, 39.8579),
    ("Madinah", "SA", 24.5247, 39.5692),
    ("Riyadh", "SA", 24.7136, 46.6753),
    ("Jeddah", "SA", 21.4858, 39.1925),
    # Malaysia
    ("Kuala Lumpur", "MY", 3.1390, 101.6869),
    ("George Town", "MY", 5.4141, 100.3288),
    ("Johor Bahru", "MY", 1.4927, 103.7414),
    # Turkey
    ("Istanbul", "TR", 41.0082, 28.9784),
    ("Ankara", "TR", 39.9334, 32.8597),
    # Egypt
    ("Cairo", "EG", 30.0444, 31.2357),
    ("Alexandria", "EG", 31.2001, 29.9187),
    # UAE
    ("Dubai", "AE", 25.2048, 55.2708),
    ("Abu Dhabi", "AE", 24.4539, 54.3773),
    # Pakistan
    ("Islamabad", "PK", 33.6844, 73.0479),
    ("Karachi", "PK", 24.8607, 67.0011),
    ("Lahore", "PK", 31.5204, 74.3587),
    # India
    ("New Delhi", "IN", 28.6139, 77.2090),
    ("Mumbai", "IN", 19.0760, 72.8777),
    ("Hyderabad", "IN", 17.3850, 78.4867),
    # Bangladesh
    ("Dhaka", "BD", 23.8103, 90.4125),
    ("Chittagong", "BD", 22.3569, 91.7832),
    # US
    ("New York", "US", 40.7128, -74.0060),
    ("Los Angeles", "US", 34.0522, -118.2437),
    ("Chicago", "US", 41.8781, -87.6298),
    # UK
    ("London", "GB", 51.5074, -0.1278),
    ("Birmingham", "GB", 52.4862, -1.8904),
    # Germany
    ("Berlin", "DE", 52.5200, 13.4050),
    ("Munich", "DE", 48.1351, 11.5820),
    # France
    ("Paris", "FR", 48.8566, 2.3522),
    ("Marseille", "FR", 43.2965, 5.3698),
    # Japan
    ("Tokyo", "JP", 35.6762, 139.6503),
    ("Osaka", "JP", 34.6937, 135.5023),
    # Australia
    ("Sydney", "AU", -33.8688, 151.2093),
    ("Melbourne", "AU", -37.8136, 144.9631),
    # Singapore
    ("Singapore", "SG", 1.3521, 103.8198),
    # Brunei
    ("Bandar Seri Begawan", "BN", 4.9031, 114.9398),
    # Qatar
    ("Doha", "QA", 25.2854, 51.5310),
    # Kuwait
    ("Kuwait City", "KW", 29.3759, 47.9774),
    # Morocco
    ("Casablanca", "MA", 33.5731, -7.5898),
    ("Rabat", "MA", 34.0209, -6.8416),
    # Iraq
    ("Baghdad", "IQ", 33.3152, 44.3661),
    # Jordan
    ("Amman", "JO", 31.9454, 35.9284),
    # Palestine
    ("Gaza", "PS", 31.5017, 34.4668),
    ("Jerusalem", "PS", 31.7683, 35.2137),
    # Nigeria
    ("Lagos", "NG", 6.5244, 3.3792),
    ("Abuja", "NG", 9.0579, 7.4951),
    # Thailand
    ("Bangkok", "TH", 13.7563, 100.5018),
]


def main():
    os.makedirs(os.path.dirname(DB_PATH), exist_ok=True)

    if os.path.exists(DB_PATH):
        os.remove(DB_PATH)

    conn = sqlite3.connect(DB_PATH)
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

        CREATE INDEX idx_cities_country ON cities(country_id);
        CREATE INDEX idx_cities_name ON cities(name);
    """)

    country_map = {}
    for name, iso2 in COUNTRIES:
        cur = conn.execute(
            "INSERT INTO countries (name, iso2) VALUES (?, ?)", (name, iso2)
        )
        country_map[iso2] = cur.lastrowid

    for city_name, iso2, lat, lon in CITIES:
        conn.execute(
            "INSERT INTO cities (name, country_id, latitude, longitude) VALUES (?, ?, ?, ?)",
            (city_name, country_map[iso2], lat, lon),
        )

    conn.commit()

    city_count = conn.execute("SELECT COUNT(*) FROM cities").fetchone()[0]
    country_count = conn.execute("SELECT COUNT(*) FROM countries").fetchone()[0]
    conn.close()

    print(f"Created {DB_PATH}")
    print(f"  {country_count} countries, {city_count} cities")


if __name__ == "__main__":
    main()
