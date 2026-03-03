# Adhan

Aplikasi waktu sholat untuk desktop GNOME, dibangun dengan GTK4 dan libadwaita.

Menampilkan jadwal sholat harian berdasarkan lokasi kota, dengan notifikasi dan suara adzan otomatis saat waktu sholat tiba.

## Screenshots

> _Coming soon_

## Fitur

- Jadwal 5 waktu sholat (Subuh, Dzuhur, Ashar, Maghrib, Isya)
- Countdown menuju waktu sholat berikutnya
- Suara adzan otomatis (Syeikh Ali Mulla)
- Database 100+ kota offline (SQLite)
- Konfigurasi metode kalkulasi (Kemenag, MWL, ISNA, dll)
- Pilihan madhab (Syafi'i / Hanafi)
- Desain Soft UI 2.0 dengan background per-waktu sholat

## Dependencies

| Package | Versi minimum |
|---------|--------------|
| GTK4 | - |
| libadwaita | >= 1.4 |
| SQLite3 | - |
| blueprint-compiler | - |
| meson | >= 0.62 |

### Install dependencies (Debian/Ubuntu)

```bash
sudo apt install libgtk-4-dev libadwaita-1-dev libsqlite3-dev blueprint-compiler meson ninja-build
```

### Install dependencies (Fedora)

```bash
sudo dnf install gtk4-devel libadwaita-devel sqlite-devel blueprint-compiler meson ninja-build
```

### Install dependencies (Arch)

```bash
sudo pacman -S gtk4 libadwaita sqlite blueprint-compiler meson ninja
```

## Build & Run

```bash
meson setup builddir
meson compile -C builddir
./builddir/src/adhan
```

Setelah mengubah file `meson.build`:

```bash
meson setup --reconfigure builddir
```

## Struktur Proyek

```
app/
├── data/                  # Database kota, GSettings schema, desktop entry
│   ├── cities.db          # SQLite database lokasi kota
│   └── sounds/            # File audio adzan
├── resources/             # GResource (CSS, gambar)
│   ├── style.css          # Soft UI 2.0 stylesheet
│   └── images/            # Background waktu sholat & icon
├── src/
│   ├── main.c             # Entry point
│   ├── application.c      # GApplication (AdwApplication)
│   ├── window.c           # Main window
│   ├── preferences.c      # Dialog pengaturan
│   ├── ui/                # Blueprint UI templates (.blp)
│   └── core/              # Business logic
│       ├── prayer_times.c # Kalkulasi waktu sholat
│       └── location.c     # Query kota dari SQLite
└── subprojects/
    └── adhan-lib/         # Vendored library kalkulasi (C)
```

## Lisensi

GPL-3.0-or-later
