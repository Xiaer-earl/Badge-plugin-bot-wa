#include <cctype>
#include <chrono>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

namespace fs = std::filesystem;
using std::string;

struct Badge { string b64; bool anim = false; string at; };
struct Data { bool on = true; std::optional<Badge> badge; };

static const fs::path FILE_ = fs::path("database") / "badge.json";
static const string T = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

string enc(const string& d) {
    string o; size_t i = 0;
    for (; i + 2 < d.size(); i += 3) {
        unsigned n = (unsigned char)d[i] << 16 | (unsigned char)d[i+1] << 8 | (unsigned char)d[i+2];
        o += T[n >> 18 & 63]; o += T[n >> 12 & 63]; o += T[n >> 6 & 63]; o += T[n & 63];
    }
    if (size_t r = d.size() - i) {
        unsigned n = (unsigned char)d[i] << 16 | (r == 2 ? (unsigned char)d[i+1] << 8 : 0);
        o += T[n >> 18 & 63]; o += T[n >> 12 & 63];
        o += r == 2 ? T[n >> 6 & 63] : '='; o += '=';
    }
    return o;
}

double kb(const string& b) {
    size_t p = 0;
    while (p < 2 && p < b.size() && b[b.size() - 1 - p] == '=') p++;
    return (b.size() / 4 * 3 - p) / 1024.0;
}

string f1(double v) { char b[32]; std::snprintf(b, sizeof b, "%.1f", v); return b; }

string now() {
    using namespace std::chrono;
    auto t = system_clock::now();
    auto ms = duration_cast<milliseconds>(t.time_since_epoch()).count() % 1000;
    std::time_t tt = system_clock::to_time_t(t);
    std::tm g{}; gmtime_r(&tt, &g);
    char b[32]; std::strftime(b, sizeof b, "%Y-%m-%dT%H:%M:%S", &g);
    char o[48]; std::snprintf(o, sizeof o, "%s.%03lldZ", b, (long long)ms);
    return o;
}

std::optional<size_t> val(const string& s, const string& k) {
    auto p = s.find("\"" + k + "\"");
    if (p == string::npos) return std::nullopt;
    p = s.find(':', p);
    if (p == string::npos) return std::nullopt;
    p = s.find_first_not_of(" \t\r\n", p + 1);
    if (p == string::npos) return std::nullopt;
    return p;
}

string str(const string& s, const string& k) {
    auto p = val(s, k);
    if (!p || s[*p] != '"') return "";
    auto e = s.find('"', *p + 1);
    return e == string::npos ? "" : s.substr(*p + 1, e - *p - 1);
}

bool flag(const string& s, const string& k, bool def) {
    auto p = val(s, k);
    if (!p) return def;
    if (s.compare(*p, 5, "false") == 0) return false;
    if (s.compare(*p, 4, "true") == 0) return true;
    return def;
}

Data readData() {
    Data d;
    std::ifstream f(FILE_, std::ios::binary);
    if (!f) return d;
    std::stringstream ss; ss << f.rdbuf();
    string s = ss.str();
    d.on = flag(s, "autobadge", true);
    string b = str(s, "buffer");
    if (!b.empty()) d.badge = Badge{b, flag(s, "isAnimated", false), str(s, "updatedAt")};
    return d;
}

void writeData(const Data& d) {
    fs::create_directories(FILE_.parent_path());
    std::ofstream f(FILE_, std::ios::binary | std::ios::trunc);
    f << "{\n  \"autobadge\": " << (d.on ? "true" : "false") << ",\n  \"badge\": ";
    if (!d.badge) f << "null\n}";
    else f << "{\n    \"buffer\": \"" << d.badge->b64 << "\",\n    \"isAnimated\": "
           << (d.badge->anim ? "true" : "false") << ",\n    \"updatedAt\": \"" << d.badge->at << "\"\n  }\n}";
}

bool animated(const string& d) {
    return d.size() > 20 && d.compare(0, 4, "RIFF") == 0 && d.compare(8, 4, "WEBP") == 0 &&
           d.compare(12, 4, "VP8X") == 0 && ((unsigned char)d[20] & 2);
}

void help() {
    std::cout << "✨ BADGE AUTO REACT STIKER\n\n"
                 "> ./badge on <file.webp>  — set stiker jadi badge\n"
                 "> ./badge on              — nyalakan lagi (badge tersimpan)\n"
                 "> ./badge off             — matikan auto react\n"
                 "> ./badge status          — cek status\n";
}

int main(int argc, char** argv) {
    string a = argc > 1 ? argv[1] : "";
    for (auto& c : a) c = std::tolower((unsigned char)c);
    if (a != "on" && a != "off" && a != "status") { help(); return 1; }

    Data d = readData();

    if (a == "status") {
        std::cout << "✨ STATUS BADGE\n\n> Auto React: " << (d.on ? "ON ✅" : "OFF ❌") << "\n> Badge: ";
        if (d.badge) {
            std::cout << "ada (" << f1(kb(d.badge->b64)) << " KB" << (d.badge->anim ? ", animasi" : "") << ")\n";
            if (!d.badge->at.empty()) std::cout << "> Diperbarui: " << d.badge->at << "\n";
        } else std::cout << "belum diset\n";
        return 0;
    }

    if (a == "off") {
        d.on = false; writeData(d);
        std::cout << "❌ AUTO REACT STIKER MATI\n\n> Badge tetap tersimpan, jalankan `badge on` buat nyalain lagi.\n";
        return 0;
    }

    if (argc < 3) {
        if (d.badge) {
            d.on = true; writeData(d);
            std::cout << "✅ AUTO REACT STIKER ON\n\n> Pakai badge yang sudah tersimpan.\n";
            return 0;
        }
        std::cout << "❌ STIKER GAK KEDETEKSI\n\n> Jalankan: ./badge on <file.webp>\n";
        return 1;
    }

    std::ifstream f(argv[2], std::ios::binary);
    std::stringstream ss; ss << f.rdbuf();
    string raw = ss.str();
    if (!f || raw.empty()) {
        std::cout << "❌ GAGAL SIMPAN BADGE\n\n> File tidak bisa dibaca: " << argv[2] << "\n";
        return 1;
    }

    try {
        d.badge = Badge{enc(raw), animated(raw), now()};
        d.on = true;
        writeData(d);
        std::cout << "✅ BADGE TERSIMPAN & AUTO REACT ON\n\n> Ukuran: " << f1(raw.size() / 1024.0)
                  << " KB\n> Tipe: " << (d.badge->anim ? "stiker animasi" : "stiker statis")
                  << "\n> Sekarang bot auto react pesan pakai stiker ini.\n";
    } catch (const std::exception& e) {
        std::cout << "❌ GAGAL SIMPAN BADGE\n\n> " << e.what() << "\n";
        return 1;
    }
    return 0;
}
