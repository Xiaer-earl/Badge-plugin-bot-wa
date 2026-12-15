# 🏷️ Badge CLI

Port dari plugin bot WhatsApp `badge.js` ke **C++20**. Tool CLI mandiri buat nyimpen stiker badge dan toggle auto react stiker, tanpa dependency eksternal.

## ✨ Fitur

- Set stiker `.webp` jadi badge (disimpan sebagai base64)
- Nyalakan / matikan auto react tanpa menghapus badge
- Cek status, ukuran badge, tipe (statis / animasi), dan waktu update
- Format `database/badge.json` kompatibel dengan versi JS
- Pure STL, tanpa library pihak ketiga

## 📦 Requirements

- Compiler C++20 (`g++` 10+ / `clang++` 12+)
- Linux, macOS, atau Termux

## 🔧 Build

```bash
g++ -std=c++20 -O2 badge.cpp -o badge
```

## 🚀 Pemakaian

| Perintah | Fungsi |
|---|---|
| `./badge on <file.webp>` | Set stiker jadi badge + nyalakan auto react |
| `./badge on` | Nyalakan lagi pakai badge yang sudah tersimpan |
| `./badge off` | Matikan auto react (badge tetap tersimpan) |
| `./badge status` | Lihat status badge |

Contoh:

```bash
./badge on stiker.webp
./badge status
./badge off
```

## 🗂️ Format Data

Data disimpan di `database/badge.json`:

```json
{
  "autobadge": true,
  "badge": {
    "buffer": "<base64>",
    "isAnimated": false,
    "updatedAt": "2026-12-15T10:00:00.000Z"
  }
}
```

## 🔄 Beda dengan Versi JS

| JS (bot WA) | C++ (CLI) |
|---|---|
| Reply stiker / caption `.badge on` | Path file `.webp` lokal |
| `downloadContentFromMessage` | Baca file langsung |
| Command owner via WhatsApp | Dijalankan dari terminal |

Deteksi animasi dilakukan lewat flag header WebP (`VP8X`).

## 📁 Struktur

```
.
├── badge.cpp
├── database/
│   └── badge.json   (dibuat otomatis)
└── README.md
```

## 📄 Lisensi

MIT. Bebas dipakai dan dimodifikasi.

## 👤 Author

**伯爵|Xiàěr / Ciel** ([@xiaer_earl](https://github.com/xiaer_earl))
