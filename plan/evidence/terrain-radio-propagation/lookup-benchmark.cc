// Micro-benchmark: terrain lookup on a native lat/lon int16 grid vs. a resampled scene-aligned float grid.
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <random>
#include <vector>

static const double A = 6378137.0, F = 1 / 298.257223563, B = A * (1 - F), E2 = F * (2 - F);
struct V { double x, y, z; };
struct M3 { double m[3][3]; V mul(const V& v) const { return {m[0][0]*v.x+m[0][1]*v.y+m[0][2]*v.z, m[1][0]*v.x+m[1][1]*v.y+m[1][2]*v.z, m[2][0]*v.x+m[2][1]*v.y+m[2][2]*v.z}; } };

static V geodeticToEcef(double lat, double lon, double alt) {
    double s = sin(lat), c = cos(lat), n = A / sqrt(1 - E2 * s * s);
    return {(n + alt) * c * cos(lon), (n + alt) * c * sin(lon), (n * (1 - E2) + alt) * s};
}
static void ecefToGeodetic(const V& p, double& lat, double& lon, double& alt) {
    lon = atan2(p.y, p.x);
    double r = sqrt(p.x * p.x + p.y * p.y), e2p = (A * A - B * B) / (B * B), th = atan2(p.z * A, r * B), st = sin(th), ct = cos(th);
    lat = atan2(p.z + e2p * B * st * st * st, r - E2 * A * ct * ct * ct);
    double s = sin(lat), n = A / sqrt(1 - E2 * s * s);
    alt = r / cos(lat) - n;
}

static const int N = 3601;                 // 1 arc-second tile
static const double LAT0 = 47, LON0 = 19;  // SW corner, degrees
static const double D2R = M_PI / 180;
static std::vector<int16_t> native(N * N);
static std::vector<float> resampled;       // scene-aligned, CELL metres
static const double CELL = 30;
static int RW, RH;

static inline double bilinearNative(double latDeg, double lonDeg) {
    double c = (lonDeg - LON0) * 3600, r = (LAT0 + 1 - latDeg) * 3600;
    int ci = (int)c, ri = (int)r; double fc = c - ci, fr = r - ri;
    const int16_t *p = &native[ri * N + ci];
    return (p[0] * (1 - fc) + p[1] * fc) * (1 - fr) + (p[N] * (1 - fc) + p[N + 1] * fc) * fr;
}
static inline double bilinearResampled(double x, double y) {
    double c = x / CELL, r = y / CELL;
    int ci = (int)c, ri = (int)r; double fc = c - ci, fr = r - ri;
    const float *p = &resampled[ri * RW + ci];
    return (p[0] * (1 - fc) + p[1] * fc) * (1 - fr) + (p[RW] * (1 - fc) + p[RW + 1] * fc) * fr;
}

// scene: origin at NW corner of the tile, x east, y south (INET convention)
static const double MPD = 111320.0;
static double cosLat0;
static inline void simpleToGeo(double x, double y, double& lat, double& lon) { lat = LAT0 + 1 - y / MPD; lon = LON0 + x / MPD / cosLat0; }
static V originEcef; static M3 l2e;
static inline void anchoredToGeo(double x, double y, double z, double& lat, double& lon) {
    V e = l2e.mul({x, -y, z}); V p = {originEcef.x + e.x, originEcef.y + e.y, originEcef.z + e.z};
    double la, lo, al; ecefToGeodetic(p, la, lo, al); lat = la / D2R; lon = lo / D2R;
}

template <class Fn> static double timeit(const char *name, long units, Fn fn) {
    double sink = 0; double best = 1e99;
    for (int rep = 0; rep < 5; rep++) {
        auto t0 = std::chrono::steady_clock::now();
        sink += fn();
        double dt = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        if (dt < best) best = dt;
    }
    printf("%-58s %9.1f ns/unit   (checksum %.3g)\n", name, best / units * 1e9, sink);
    return best / units * 1e9;
}

int main() {
    std::mt19937 rng(1);
    // smooth-ish synthetic terrain
    for (int r = 0; r < N; r++) for (int c = 0; c < N; c++)
        native[r * N + c] = (int16_t)(500 + 300 * sin(r * 0.01) * cos(c * 0.013) + 50 * sin(r * 0.11 + c * 0.07));
    cosLat0 = cos((LAT0 + 1) * D2R);
    double lat0r = (LAT0 + 1) * D2R, lon0r = LON0 * D2R;
    originEcef = geodeticToEcef(lat0r, lon0r, 0);
    double sl = sin(lat0r), cl = cos(lat0r), so = sin(lon0r), co = cos(lon0r);
    l2e = {{{-so, -sl * co, cl * co}, {co, -sl * so, cl * so}, {0, cl, sl}}}; // ENU -> ECEF
    double W = 1 * MPD * cosLat0, H = 1 * MPD;
    RW = (int)(W / CELL) - 1; RH = (int)(H / CELL) - 1;
    resampled.resize((size_t)RW * RH);
    for (int r = 0; r < RH; r++) for (int c = 0; c < RW; c++) { double la, lo; simpleToGeo(c * CELL, r * CELL, la, lo); resampled[(size_t)r * RW + c] = bilinearNative(la, lo); }
    printf("native: %dx%d int16 = %.1f MB;  resampled: %dx%d float = %.1f MB\n", N, N, N * (double)N * 2 / 1e6, RW, RH, RW * (double)RH * 4 / 1e6);

    // random links: 10 km long, inside the scene with margin
    const int LINKS = 20000, SAMPLES = 334; const double LEN = 10000;
    std::uniform_real_distribution<double> ux(LEN + 500, W - LEN - 1500), uy(LEN + 500, H - LEN - 1500), ua(0, 2 * M_PI);
    struct Link { double x1, y1, x2, y2; }; std::vector<Link> links(LINKS);
    for (auto& l : links) { l.x1 = ux(rng); l.y1 = uy(rng); double a = ua(rng); l.x2 = l.x1 + LEN * cos(a); l.y2 = l.y1 + LEN * sin(a); }

    puts("\n-- single point lookup (random positions) --");
    timeit("resampled grid", LINKS, [&] { double s = 0; for (auto& l : links) s += bilinearResampled(l.x1, l.y1); return s; });
    timeit("native grid, Simple coordinate system", LINKS, [&] { double s = 0, la, lo; for (auto& l : links) { simpleToGeo(l.x1, l.y1, la, lo); s += bilinearNative(la, lo); } return s; });
    timeit("native grid, Wgs84Anchored coordinate system", LINKS, [&] { double s = 0, la, lo; for (auto& l : links) { anchoredToGeo(l.x1, l.y1, 0, la, lo); s += bilinearNative(la, lo); } return s; });

    puts("\n-- 10 km profile, 334 samples (unit = one whole profile) --");
    timeit("resampled grid, step in scene x/y", LINKS, [&] { double s = 0; for (auto& l : links) { double dx = (l.x2 - l.x1) / (SAMPLES - 1), dy = (l.y2 - l.y1) / (SAMPLES - 1), x = l.x1, y = l.y1, mx = -1e9; for (int i = 0; i < SAMPLES; i++, x += dx, y += dy) mx = std::max(mx, bilinearResampled(x, y)); s += mx; } return s; });
    timeit("native grid, endpoints converted (anchored), step lat/lon", LINKS, [&] { double s = 0; for (auto& l : links) { double a1, o1, a2, o2; anchoredToGeo(l.x1, l.y1, 0, a1, o1); anchoredToGeo(l.x2, l.y2, 0, a2, o2); double da = (a2 - a1) / (SAMPLES - 1), dO = (o2 - o1) / (SAMPLES - 1), mx = -1e9; for (int i = 0; i < SAMPLES; i++, a1 += da, o1 += dO) mx = std::max(mx, bilinearNative(a1, o1)); s += mx; } return s; });
    timeit("native grid, every sample converted, Simple", LINKS, [&] { double s = 0; for (auto& l : links) { double dx = (l.x2 - l.x1) / (SAMPLES - 1), dy = (l.y2 - l.y1) / (SAMPLES - 1), x = l.x1, y = l.y1, mx = -1e9, la, lo; for (int i = 0; i < SAMPLES; i++, x += dx, y += dy) { simpleToGeo(x, y, la, lo); mx = std::max(mx, bilinearNative(la, lo)); } s += mx; } return s; });
    timeit("native grid, every sample converted, Wgs84Anchored", LINKS, [&] { double s = 0; for (auto& l : links) { double dx = (l.x2 - l.x1) / (SAMPLES - 1), dy = (l.y2 - l.y1) / (SAMPLES - 1), x = l.x1, y = l.y1, mx = -1e9, la, lo; for (int i = 0; i < SAMPLES; i++, x += dx, y += dy) { anchoredToGeo(x, y, 0, la, lo); mx = std::max(mx, bilinearNative(la, lo)); } s += mx; } return s; });
    return 0;
}
