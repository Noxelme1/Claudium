// Structure styles: they give a layout its shape and leave the decoration to the creator. Every style has two drawings,
// the face of a block and what grows out of a platform into the space the player never uses.
#include "Hand.hpp"

namespace deco {
namespace {

// A plate with a border.
void plate(Hand const& d, float u, float v, float w, float h, float line, int rim, int body, int zo) {
    d.rect(u, v, w, h, rim, zo);
    if (w > line * 2 + .5f && h > line * 2 + .5f) d.rect(u, v, w - line * 2, h - line * 2, body, zo + 1);
}
void hollow(Hand const& d, float u, float v, float w, float h, float line, int slot, int zo) {
    for (int e : {-1, 1}) { d.rect(u, v + e * (h - line) / 2, w, line, slot, zo); d.rect(u + e * (w - line) / 2, v, line, h - line * 2, slot, zo); }
}
// Stands at v0 and goes up to v1.
void pipe(Hand const& d, float u, float v0, float v1, float w, int body, int lit, int zo) {
    float h = v1 - v0, m = (v0 + v1) / 2;
    d.rect(u, m, w, h, lit, zo); d.rect(u + .4f, m, w - 3, h, body, zo + 1); d.rect(u - w * .2f, m, w * .14f, h, lit, zo + 2);
}

// ---- faces: u and v from the middle of the block, w and h what the outline leaves free ----
void face(Hand const& d, Build b, float w, float h, CraftBox const& box, bool lean, Rng& rng) {
    bool tall = h > w; float m = std::min(w, h), l = std::max(w, h);
    // The same drawing for upright and lying blocks: along the long side and across it.
    auto bar = [&](float along, float across, float la, float lc, int slot, int zo) { if (tall) d.rect(across, along, lc, la, slot, zo); else d.rect(along, across, la, lc, slot, zo); };
    auto spot = [&](float along, float across) { return tall ? P{across, along} : P{along, across}; };
    switch (b) {
        case Build::Steps:
            // A flight of steps seen from above.
            for (int i = 0; i < 6; i++) { float o = 4 + i * 11.f; if (m - o * 2 < 5) break; d.rect(0, 0, w - o * 2, h - o * 2, i % 2 ? Fill : Texture, 5 + i); if (i == 0) hollow(d, 0, 0, w - o * 2, h - o * 2, 1.2f, Detail, 12); }
            break;
        case Build::Pillars: {
            // Sunken panels between flat pilasters.
            int n = std::max(1, int(l / std::max(70.f, m * 1.7f) + .4f)); if (n % 2 == 0) n--;
            float o = l / n;
            for (int i = 0; i < n; i++) {
                float t = (i + .5f - n / 2.f) * o; P c = spot(t, 0); float a = o - 9, q = m - 7; if (a < 6 || q < 6) continue;
                float pw = tall ? q : a, ph = tall ? a : q;
                plate(d, c.x, c.y, pw, ph, 1.3f, Detail, Texture, 5);
                if (std::min(pw, ph) > 26) plate(d, c.x, c.y, pw - 14, ph - 14, 1, Detail, Fill, 7);
                if (i) { bar((i - n / 2.f) * o, 0, 3.4f, m, Main, 7); }
            }
            break; }
        case Build::Girders: {
            // Flanges on the long sides, crosses between them.
            float q = std::min(m, 84.f); int rows = std::max(1, int(m / 84 + .45f)); q = m / rows; int n = std::max(1, int(l / q + .5f)); float o = l / n, t = q > 50 ? 4.5f : 2.6f;
            d.rect(0, 0, w, h, Texture, 5);
            for (int j = 0; j <= rows; j++) bar(0, (j - rows / 2.f) * q, l, t * .9f, Detail, 7);
            for (int j = 0; j < rows; j++) for (int i = 0; i < n; i++) {
                float a = (i - n / 2.f) * o, c = (j - rows / 2.f) * q;
                P p = spot(a, c), r = spot(a + o, c + q), s = spot(a, c + q), v = spot(a + o, c);
                d.bar(p.x, p.y, r.x, r.y, t, Detail, 6); d.bar(s.x, s.y, v.x, v.y, t, Detail, 6);
                if (q < 40) { if (i) bar(a, c + q / 2, t * .9f, q, Detail, 7); continue; }
                P k = spot(a + o / 2, c + q / 2); d.gem(k.x, k.y, t * 4, t * 4, Main, 8); if (!lean) d.disc(k.x, k.y, t * 1.1f, t * 1.1f, Fill, 9);
                if (i) bar(a, c + q / 2, t * .9f, q, Detail, 7);
            }
            break; }
        case Build::Rock: {
            // Broken faces along the rim, a few cracks that run inwards.
            for (int side = 0; side < 4; side++) {
                if (!(box.open >> side & 1)) continue;
                float len = side % 2 ? h : w, off = side % 2 ? w / 2 : h / 2; Hand f = d; f.a = d.a + side * PI / 2; f.z = 5;
                for (float u = -len / 2 + rng.range(0, 8); u < len / 2 - 10;) {
                    float a = std::min(rng.range(18, 44), len / 2 - u), deep = std::min(off * .8f, rng.range(8, 20)), c = u + a * rng.range(.3f, .7f);
                    f.quad({u, off + 2}, {u + a, off + 2}, {c + a * .14f, off - deep}, {c - a * .1f, off - deep * .8f}, rng.next() < .5f ? Texture : Detail, 5);
                    u += a + rng.range(1, 9);
                }
            }
            if (m > 40 && !lean) for (int i = 0, n = std::max(1, int(w * h / 7000)); i < n; i++) {
                P p {rng.range(-.38f, .38f) * w, rng.range(-.2f, .3f) * h}; float r = rng.range(0, 360);
                for (int k = 0; k < 3; k++) { float a = rng.range(9, 20); P q {p.x + std::sin(r * DEG) * a, p.y + std::cos(r * DEG) * a}; if (std::abs(q.x) > w / 2 - 4 || std::abs(q.y) > h / 2 - 4) break; d.bar(p.x, p.y, q.x, q.y, 2.2f - k * .5f, Detail, 6); p = q; r += rng.range(-65, 65); }
            }
            break; }
        case Build::Chains: {
            // Riveted plates with an eye bolt.
            int n = std::max(1, int(l / 78 + .5f)); float o = l / n;
            for (int i = 0; i < n; i++) {
                P c = spot((i + .5f - n / 2.f) * o, 0); float pw = (tall ? m : o) - 6, ph = (tall ? o : m) - 6; if (std::min(pw, ph) < 8) continue;
                plate(d, c.x, c.y, pw, ph, 1.2f, Detail, Texture, 5);
                float s = std::min({pw, ph, 46.f});
                if (!lean) for (int e : {-1, 1}) for (int f : {-1, 1}) if (std::min(pw, ph) > 18) d.disc(c.x + e * (pw / 2 - 5), c.y + f * (ph / 2 - 5), 3.2f, 3.2f, Main, 7);
                d.put(405, c.x, c.y, 0, s * .024f, s * .024f, Main, 7); d.put(405, c.x, c.y, 0, s * .019f, s * .019f, Fill, 8); d.put(405, c.x, c.y, 0, s * .009f, s * .009f, Detail, 9);
            }
            break; }
        case Build::Angles: {
            // Wide slanted slabs next to narrow ones. They run through the whole level, a field only shows its part.
            auto slab = [&](float lo, float hi, int slot) {       // between two lines x - y = const
                std::vector<P> p {{-w / 2, -h / 2}, {w / 2, -h / 2}, {w / 2, h / 2}, {-w / 2, h / 2}};
                for (int e : {0, 1}) {
                    std::vector<P> q; auto in = [&](P c) { float v = c.x - c.y; return e ? hi - v : v - lo; };
                    for (size_t i = 0; i < p.size(); i++) { P c = p[i], n = p[(i + 1) % p.size()]; float u = in(c), v = in(n); if (u >= 0) q.push_back(c); if ((u >= 0) != (v >= 0)) { float t = u / (u - v); q.push_back({c.x + (n.x - c.x) * t, c.y + (n.y - c.y) * t}); } }
                    p = std::move(q);
                }
                for (size_t i = 2; i < p.size(); i++) d.tri(p[0], p[i - 1], p[i], slot, 5);
            };
            float at = d.x - d.y, half = (w + h) / 2; constexpr float STEP = 78;
            for (int i = int(std::floor((at - half) / STEP)); i * STEP < at + half; i++) { slab(i * STEP - at, i * STEP + 34 - at, Texture); slab(i * STEP + 42 - at, i * STEP + 50 - at, Main); }
            break; }
        case Build::Chunks: {
            // Squares of very different size, never in a row.
            std::vector<std::array<float, 3>> had; int want = lean ? 3 : std::clamp(int(w * h / 900), 2, 22);
            for (int i = 0, tries = 0; i < want && tries < 90; tries++) {
                float s = m * (i == 0 ? rng.range(.5f, .66f) : rng.range(.1f, .4f)); s = std::clamp(s, 4.f, i ? 34.f : 62.f);
                float u = rng.range(-1, 1) * (w - s - 6) / 2, v = rng.range(-1, 1) * (h - s - 6) / 2;
                bool ok = true; for (auto& o : had) ok = ok && (std::abs(o[0] - u) > (o[2] + s) / 2 + 3 || std::abs(o[1] - v) > (o[2] + s) / 2 + 3);
                if (!ok) continue;
                had.push_back({u, v, s}); i++;
                if (i % 3 == 2) hollow(d, u, v, s, s, 1.3f, Main, 6); else { d.rect(u, v, s, s, Detail, 5); d.rect(u + .9f, v - .9f, s - 1.8f, s - 1.8f, Texture, 6); if (s > 22) hollow(d, u, v, s * .5f, s * .5f, 1.2f, Detail, 7); }
            }
            break; }
        case Build::Bricks: {
            // The courses run through from block to block, so they hang on the grid of the level.
            float x0 = d.x - w / 2, x1 = d.x + w / 2, y0 = d.y - h / 2, y1 = d.y + h / 2;
            for (int j = int(std::floor(y0 / 15)); j * 15 < y1; j++) {
                float lo = std::max(y0, j * 15.f), hi = std::min(y1, j * 15 + 15.f); if (hi - lo < 3) continue;
                if (lo == j * 15.f) d.rect(0, lo - d.y, w, 1.3f, Detail, 6);
                for (int i = int(std::floor(x0 / 30)) - 1; i * 30 < x1; i++) {
                    float a = i * 30 + (j & 1 ? 15.f : 0.f); if (a > x0 + 2 && a < x1 - 2) d.rect(a - d.x, (lo + hi) / 2 - d.y, 1.3f, hi - lo, Detail, 6);
                    float l_ = std::max(x0, a), r_ = std::min(x1, a + 30); auto own = Rng{uint64_t(int64_t(i) * 7919 + int64_t(j) * 104729 + 99)};
                    if (!lean && r_ - l_ > 4 && own.next() < .28f) d.rect((l_ + r_) / 2 - d.x, (lo + hi) / 2 - d.y, r_ - l_, hi - lo, Texture, 5);
                }
            }
            break; }
        case Build::Arches: {
            // Blind arches. Low blocks get a moulding with a keystone.
            if (h < 44) {
                int n = std::max(1, int(w / 64 + .5f)); float o = w / n;
                for (int e : {-1, 1}) d.rect(0, e * (h / 2 - 4), w, 1.6f, Detail, 6);
                for (int i = 0; i < n; i++) { float u = (i + .5f - n / 2.f) * o; d.quad({u - 7, h / 2 - 3}, {u + 7, h / 2 - 3}, {u + 4, -h / 2 + 3}, {u - 4, -h / 2 + 3}, Detail, 7); d.quad({u - 5, h / 2 - 4.4f}, {u + 5, h / 2 - 4.4f}, {u + 2.6f, -h / 2 + 4.4f}, {u - 2.6f, -h / 2 + 4.4f}, Texture, 8); }
                break;
            }
            int rows = std::max(1, int(h / 120 + .4f)); float r = h / rows, a = std::clamp(r * .5f, 20.f, 46.f); int n = std::max(1, int(w / (a + 14))); float o = w / n; a = std::min(a, o - 7);
            for (int j = 0; j < rows; j++) for (int i = 0; i < n; i++) {
                float u = (i + .5f - n / 2.f) * o, bottom = (j - rows / 2.f) * r + 6, top = bottom + r - 14 - a / 2;
                if (top - bottom < 4 || a < 8) continue;
                d.disc(u, top, a, a, Detail, 5); d.rect(u, (top + bottom) / 2, a, top - bottom, Detail, 5);
                d.disc(u, top, a - 5, a - 5, Texture, 6); d.rect(u, (top + bottom) / 2, a - 5, top - bottom, Texture, 6);
                d.rect(u, bottom, a + 5, 2.4f, Main, 7); d.rect(u, top + a / 2, 4.4f, 6, Main, 7);
            }
            break; }
        case Build::Pipes: {
            // Pipes along the long side, each with its own collars.
            int n = m < 34 ? 1 : m < 80 ? 2 : m < 130 ? 3 : 4; float o = m / n;
            for (int i = 0; i < n; i++) {
                float c = (i + .5f - n / 2.f) * o, t = std::min(o * (i % 2 ? .34f : .56f), 30.f); if (t < 4) continue;
                bar(0, c, l, t, Detail, 5); bar(0, c - t * .06f, l, t - 2.6f, Texture, 6); bar(0, c + t * .24f, l, t * .12f, Main, 7);
                float step = std::clamp(t * 5, 50.f, 120.f);
                for (float a = -l / 2 + step * (i % 2 ? .3f : .6f); a < l / 2 - 5; a += step) { bar(a, c, 6, t + 5, Main, 8); bar(a, c, 3.4f, t + 2.4f, Detail, 9); }
                if (i == n / 2 && m > 50 && !lean) { P p = spot(0, c); d.wheel(p.x, p.y, std::min(o * .9f, 34.f), 10, Main, Fill, 10); }
            }
            break; }
        case Build::Crystals: {
            // Cut faces: a net of triangles, its outer knots lie on the sides.
            float s = lean ? 74.f : 46.f; int nx = std::max(1, int(w / s + .5f)), ny = std::max(1, int(h / s + .5f));
            auto knot = [&](int i, int j) { auto r = Rng{uint64_t(int64_t(d.x + i * 31) * 7919 + int64_t(d.y + j * 17) * 104729)}; float a = w / nx, b_ = h / ny;
                return P{-w / 2 + i * a + (i && i < nx ? r.range(-.3f, .3f) * a : 0), -h / 2 + j * b_ + (j && j < ny ? r.range(-.3f, .3f) * b_ : 0)}; };
            for (int i = 0; i < nx; i++) for (int j = 0; j < ny; j++) {
                P p = knot(i, j), q = knot(i + 1, j), r = knot(i + 1, j + 1), t = knot(i, j + 1);
                auto shade = [&] { float v = rng.next(); return v < .36f ? int(Texture) : v < .6f || nx * ny < 2 ? int(Detail) : -1; };
                auto tri = [&](P a, P b_, P c) { if (int k = shade(); k >= 0) d.tri(a, b_, c, k, 5); };
                if ((i + j) % 2) { tri(p, q, r); tri(p, r, t); } else { tri(p, q, t); tri(q, r, t); }
            }
            break; }
        case Build::Drops: {
            // Something thick runs down from the upper side.
            bool top = box.open & 1; if (!top && m < 46) break;
            float u = -w / 2, high = h / 2 + 3;
            if (top) while (u < w / 2 - 5) { float a = std::min(rng.range(11, 20), w / 2 - u); if (w / 2 - u - a < 7) a = w / 2 - u; float l_ = std::min(h * .78f, rng.range(8, 20) + (rng.next() < .35f ? h * rng.range(.15f, .45f) : 0)); d.rect(u + a / 2, high - l_ / 2, a, l_, Texture, 5); d.disc(u + a / 2, high - l_, a, a, Texture, 5); if (l_ > 20) d.rect(u + a * .3f, high - l_ * .55f, 1.8f, l_ * .5f, Main, 6); u += a; }
            for (int i = 0, n = lean ? 1 : std::min(9, int(w * h / 2600)); i < n; i++) { float s = rng.range(5, 15); P p {rng.range(-1, 1) * (w / 2 - 12), rng.range(-1, top ? -.1f : 1) * (h / 2 - 12)}; d.disc(p.x, p.y, s, s, Texture, 5); d.disc(p.x - s * .17f, p.y + s * .17f, s * .3f, s * .3f, Main, 6); }
            break; }
        case Build::Hexes: {
            // A comb on the grid of the level, with holes in it.
            float x0 = d.x - w / 2, x1 = d.x + w / 2, y0 = d.y - h / 2, y1 = d.y + h / 2, z = m < 29 ? .44f : m < 60 ? .62f : 1, a = 22.5f * z, c = 26 * z, ox = m < 60 && tall ? d.x : 0, oy = m < 60 && !tall ? d.y - c / 4 : 0;
            for (int i = int((x0 - ox) / a) - 1; ox + i * a < x1; i++) for (int j = int((y0 - oy) / c) - 1; oy + j * c < y1; j++) {
                float x = ox + i * a, y = oy + j * c + (i & 1 ? c / 2 : 0); if (x - 15 * z < x0 || x + 15 * z > x1 || y - 12.5f * z < y0 || y + 12.5f * z > y1) continue;
                float r = Rng{uint64_t(int64_t(i) * 7919 + int64_t(j) * 104729 + 7)}.next(); if (r > (lean ? .4f : .74f)) continue;
                auto hex = [&](float k, int slot, int zo) { d.put(405, x - d.x, y - d.y, 0, k * z, k * z, slot, zo); }; hex(.94f, r < .2f ? Main : Detail, 5); hex(z < 1 ? .76f : .82f, r < .4f ? Texture : Fill, 6); if (r < .2f) hex(.4f, Detail, 7);
            }
            break; }
        default: break;
    }
}

// ---- growth: u along the platform, v away from it ----
// Where a long platform is carried. Returns the places and how far they are apart.
std::pair<int, float> spread(float len, float every) { int n = std::max(1, int(len / every + .5f)); return {n, len / n}; }

void grow(Hand const& d, Build b, BuildSite const& s, bool lean, Rng& rng) {
    float L = s.len, D = s.deep;
    constexpr float T = 1.8f;
    switch (b) {
        case Build::Steps: {
            auto [n, o] = spread(L, 210);
            for (int i = 0; i < n; i++) {
                float c = (i + .5f - n / 2.f) * o, w = o, v = 0, in = std::clamp(o * .1f, 5.f, 18.f);
                for (int k = 0; k < 5; k++) { w -= in * 2; float h = 13 + k * 4.f; if (w < 9 || v + h > D) break; plate(d, c, v + h / 2, w, h, T, Near, Far, 8 - k); if (w > 44 && !lean) d.rect(c, v + h / 2, w - 22, 2, Near, 10); v += h - T; }
            }
            break; }
        case Build::Pillars: {
            auto [n, o] = spread(L, 120); float w = o < 64 ? o * .56f : std::clamp(o * .34f, 22.f, 34.f);
            if (L > 50) plate(d, 0, 5, L - 8, 10, T, Near, Far, 7);
            for (int i = 0; i < n; i++) {
                float c = (i + .5f - n / 2.f) * o;
                plate(d, c, D / 2, w, D, T, Near, Far, 5);
                if (!lean && w > 15) for (int e : {-1, 0, 1}) d.rect(c + e * w * .25f, D / 2, 1.5f, D - 40, Near, 7);
                for (bool end : {false, true}) { if (end && D < 64) break; auto v = [&](float q) { return end ? D - q : q; }; plate(d, c, v(13), w + 14, 7, T, Near, Far, 9); plate(d, c, v(20), w + 7, 7, T, Near, Far, 9); if (end || L <= 50) plate(d, c, v(5), w + 20, 10, T, Near, Far, 9); }
            }
            break; }
        case Build::Girders: {
            float t = 2.4f; if (L > 80) { int n = std::max(2, int(L / 22)); float o = (L - 8) / n; d.rect(0, 16, L - 8, t, Near, 7); for (int i = 0; i < n; i++) { float a = -L / 2 + 4 + i * o; d.bar(a, i % 2 ? 16 : 0, a + o, i % 2 ? 0 : 16, t * .8f, Near, 7); } }
            auto [n, o] = spread(L, 170); float w = o < 64 ? o * .72f : std::clamp(o * .3f, 24.f, 38.f);
            for (int i = 0; i < n; i++) { float c = (i + .5f - n / 2.f) * o; d.rect(c, D / 2, w - 3, D, Far, 4); d.lattice(c, 0, w, D, t, Near, 6); if (s.stands) plate(d, c, D - 4, w + 14, 8, T, Near, Far, 8); }
            break; }
        case Build::Rock: {
            // A root of stone, lit from one side.
            float H = std::min(D, std::clamp(L * .62f, 22.f, 150.f)), lean_ = rng.range(-.16f, .16f); int n = std::max(3, int(L / 26));
            std::vector<P> low; for (int i = 0; i <= n; i++) { float t = float(i) / n, q = 1 - std::pow(std::abs(t * 2 - 1 - lean_) / (1 + std::abs(lean_)), 1.35f); low.push_back({(t - .5f) * (L - 3), i == 0 || i == n ? 0 : std::max(6.f, H * q * rng.range(.66f, 1.06f))}); }
            for (int i = 0; i < n; i++) {
                P a = low[i], c = low[i + 1]; bool lit = c.y > a.y;
                if (a.y < .5f) d.tri({a.x, 0}, {c.x, 0}, c, lit ? Near : Far, 5); else if (c.y < .5f) d.tri({a.x, 0}, {c.x, 0}, a, lit ? Near : Far, 5); else d.quad({a.x, 0}, {c.x, 0}, c, a, lit ? Near : Far, 5);
                // A second face, so that the stone has a thickness.
                if (std::min(a.y, c.y) > 16 && !lean) d.tri({(a.x + c.x) / 2, 2}, a, c, lit ? Far : Near, 6);
            }
            if (D > H + 30) for (int i = 0; i < (lean ? 1 : 3); i++) { float k = rng.range(5, 12), u = rng.range(-.3f, .3f) * L, v = H + 10 + i * 13.f; if (v + k > D) break; d.tri({u - k, v}, {u + k * .9f, v - k * .3f}, {u + k * .1f, v + k}, i % 2 ? Near : Far, 5); }
            break; }
        case Build::Chains: {
            int n = std::clamp(int(L / 46 + .5f), 1, 7); float o = L / n;
            for (int i = 0; i < n; i++) {
                float c = (i + .5f - n / 2.f) * o + (n > 1 ? rng.range(-6, 6) : 0), l = s.up ? D : std::min(D - 24, rng.range(26, 130)); if (l < 10) continue;
                plate(d, c, 4, 20, 8, T, Near, Far, 8); d.chain(c, 9, l, 8.5f, Near, 7);
                if (l == D) continue;
                // What hangs on it: a block or a hook.
                float q = rng.range(13, 24);
                if (rng.pick(2) == 0) { plate(d, c, l + q / 2, q, q, T, Near, Far, 8); d.rect(c, l + q / 2, q * .36f, q * .36f, Near, 10); }
                else { plate(d, c, l + 3, 10, 7, T, Near, Far, 8); d.ribbon(8, Hand::spiral(c, l + 15, 8, 8, 0, 250), 3.6f, 1.4f, Near, 8); }
            }
            break; }
        case Build::Angles: {
            // An upside-down roof, cut into slabs by slanted gaps.
            auto [n, o] = spread(L, 190);
            for (int i = 0; i < n; i++) {
                float c = (i + .5f - n / 2.f) * o, half = o / 2 - 3, H = std::min(D, half * 1.1f), cut = 5;
                auto side = [&](float v) { return half * (1 - v / (half * 1.1f)); };
                float q[] {0, std::min(H, std::max(12.f, H * .3f)), std::min(H, std::max(24.f, H * .62f)), H};
                for (int k = 0; k < 3; k++) {
                    float a = q[k] + (k ? cut : 0), e = q[k + 1]; if (e - a < 5) continue;
                    float wa = side(a), we = side(e); int edge = k == 1 ? Far : Near;
                    if (we < 1) d.tri({c - wa, a}, {c + wa, a}, {c, e}, k == 1 ? Near : Far, 5); else d.quad({c - wa, a}, {c + wa, a}, {c + we, e}, {c - we, e}, k == 1 ? Near : Far, 5);
                    if (k != 1) for (int f : {-1, 1}) d.bar(c + f * wa, a, c + f * we, e, T, edge, 6);
                    else if (wa > 30 && !lean) for (int f = -2; f <= 2; f++) { float u = f * wa * .32f, h = e - a; if (std::abs(u) + h > we) continue; d.bar(c + u - h * .4f, a + 1, c + u + h * .4f, e - 1, 3, Far, 6); }
                }
            }
            break; }
        case Build::Chunks: {
            // The platform falls apart from below.
            int n = std::max(1, int(L / 15)); float o = L / n, most = std::min(D, std::clamp(L * .5f, 24.f, 110.f));
            for (int i = 0; i < n;) {
                int k = std::min(n - i, 1 + rng.pick(3)); float w = k * o, u = -L / 2 + i * o + w / 2, mid = 1 - std::abs(u) / (L / 2 + 15), h = std::min(most, 8 + most * mid * rng.range(.2f, .8f));
                plate(d, u, h / 2, w - 1, h, T, Near, Far, 5); if (h > 22 && w > 20 && !lean) hollow(d, u + rng.range(-3, 3), h * .6f, 9, 9, 1.4f, Near, 7);
                float v = h; for (int j = 0; j < (lean ? 1 : 3); j++) { float q = rng.range(4, 13) * (1 - j * .22f); v += q / 2 + rng.range(5, 13); if (v + q > D || rng.next() > .3f + mid * .5f) break; d.rect(u + rng.range(-.4f, .4f) * w, v, q, q, j % 2 ? Far : Near, 5); v += q / 2; }
                i += k;
            }
            break; }
        case Build::Bricks: {
            // Masonry that stands where it can and is broken where it ends in the air.
            int rows = int((s.stands ? D : std::min(D, std::clamp(L * .5f, 30.f, 105.f))) / 15); float a = -L / 2, e = L / 2;
            if (L > 150 && s.stands) { auto [n, o] = spread(L, 150); for (int i = 0; i < n; i++) { Hand f = d; P c = d.at((i + .5f - n / 2.f) * o, 0); f.x = c.x; f.y = c.y; grow(f, b, {o * .42f, D, true, s.up}, lean, rng); } plate(d, 0, 7, L - 4, 14, T, Near, Far, 8); break; }
            for (int j = 0; j < rows; j++) {
                float v = j * 15 + 7.5f;
                if (!s.stands && j) { a += rng.range(0, 1) * L * .22f; e -= rng.range(0, 1) * L * .22f; } else if (!j) { a += 4; e -= 4; }
                if (e - a < 9) break;
                for (float u = a - (j % 2 ? 15 : 0); u < e; u += 30) { float l = std::max(a, u), r = std::min(e, u + 30); if (r - l > 4) d.rect((l + r) / 2, v, r - l - 1.6f, 13.4f, rng.next() < .3f ? Near : Far, 5); }
            }
            break; }
        case Build::Arches: {
            // An aqueduct: every pier opens into two quarter arches.
            auto [n, o] = spread(L, 92); float w = std::clamp(o * .24f, 10.f, 20.f), r = std::min((o - w) / 2, D - 8); if (r < 5) break;
            for (int i = 0; i < n; i++) {
                float c = (i + .5f - n / 2.f) * o;
                float end = s.stands ? D : std::min(D, r + 34);
                plate(d, c, end / 2, w, end, T, Near, Far, 6);
                if (s.stands) plate(d, c, D - 4, w + 10, 8, T, Near, Far, 8); else for (int k = 0; k < 2; k++) plate(d, c, end + 2 + k * 5, w - 3 - k * 5, 7, T, Near, Far, 8);
                plate(d, c, r + 5, w + 7, 6, T, Near, Far, 8);
                int q = lean || r < 24 ? 3 : 4;
                for (int f : {-1, 1}) for (int k = 0; k < q; k++) {
                    auto at = [&](int j) { float t = j * 90.f / q * DEG; return P{c + f * (w / 2 + r - std::cos(t) * r), 4 + r - std::sin(t) * r}; };
                    P p = at(k), g = at(k + 1); d.quad({p.x, 0}, {g.x, 0}, g, p, Far, 5); d.bar(p.x, p.y, g.x, g.y, T * 1.2f, Near, 7);
                }
            }
            break; }
        case Build::Wire: {
            // The outline again and again, smaller each time, tied together at the corners.
            auto [n, o] = spread(L, 200); float last = 0;
            for (int i = 0; i < n; i++) {
                float c = (i + .5f - n / 2.f) * o, w = o - 4, v = 0; last = w;
                for (int k = 0; k < 4; k++) {
                    float next = v + 16 + k * 8, q = w * (.8f - k * .06f); if (next > D || q < 7) break;
                    d.rect(c, next, q, 1.7f, Near, 6); for (int e : {-1, 1}) d.bar(c + e * w / 2, v, c + e * q / 2, next, 1.7f, Near, 6);
                    if (q > 60 && !lean) d.bar(c, v, c, next, 1.2f, Far, 5); v = next; w = q;
                }
                if (v > 0 && v + w * .5f < D) for (int e : {-1, 1}) d.bar(c + e * w / 2, v, c, v + w * .5f, 1.7f, Near, 6);
            }
            (void)last; break; }
        case Build::Pipes: {
            int n = std::clamp(int(L / 44 + .5f), 1, 8); float o = L / n;
            for (int i = 0; i < n; i++) {
                float w = std::min(rng.range(8, 20), o - 5), c = (i + .5f - n / 2.f) * o + rng.range(-.5f, .5f) * std::max(0.f, o - w - 12), l = s.stands || rng.next() < .5f ? D : std::min(D, rng.range(30, 110)); if (w < 5) continue;
                pipe(d, c, 0, l, w, Far, Near, 5); plate(d, c, 4, w + 7, 8, T, Near, Far, 9);
                for (float v = rng.range(30, 60); v < l - 10; v += rng.range(50, 90)) plate(d, c, v, w + 5, 7, T, Near, Far, 9);
                if (l < D) { d.rect(c, l + 3, w + 7, 6, Near, 9); d.rect(c, l + 6.5f, w - 1, 3, Far, 9); }
                // Some are joined to their neighbour.
                if (i + 1 < n && rng.next() < .4f && l > 40) { float v = rng.range(20, std::min(l - 12, 70.f)); d.rect(c + o / 2, v, o, 6, Near, 3); d.rect(c + o / 2, v, o, 6 - T * 2, Far, 4); }
            }
            break; }
        case Build::Crystals: {
            int n = std::max(2, int(L / 19)); float most = std::min(D, std::clamp(L * .55f, 26.f, 120.f));
            for (int i = 0; i < n; i++) { float t = (i + .5f) / n * 2 - 1, mid = 1 - std::abs(t), h = most * (.3f + mid * .7f) * (i % 2 ? .6f : 1) * rng.range(.8f, 1.05f); d.crystal(t * (L / 2 - 6), -2, std::clamp(h * .34f, 9.f, 26.f), h, t * 24 + rng.range(-6, 6), Far, Near, i % 2 ? 5 : 7); }
            break; }
        case Build::Drops: {
            float u = -L / 2 + 2, most = std::min(D - 12, std::clamp(L * .5f, 18.f, 90.f));
            while (u < L / 2 - 6) {
                float w = std::min(rng.range(11, 22), L / 2 - 2 - u); if (L / 2 - 2 - u - w < 8) w = L / 2 - 2 - u;
                float mid = 1 - std::abs(u + w / 2) / (L / 2), h = std::max(3.f, most * (.15f + mid * rng.range(.2f, .85f))); d.rect(u + w / 2, h / 2, w, h, Far, 5); d.disc(u + w / 2, h, w, w, Far, 5);
                if (h > 16) { d.rect(u + w * .32f, h * .55f, 2, h * .7f, Near, 6); d.disc(u + w * .32f, h * .9f, 2, 2, Near, 6); }
                if (h > 30 && rng.next() < .6f && h + w * 1.7f < D) { float q = w * .5f; d.disc(u + w / 2, h + w * .5f + q + 2, q, q, Far, 5); d.disc(u + w / 2 - q * .16f, h + w * .5f + q + 2.4f, q * .3f, q * .3f, Near, 6); }
                u += w;
            }
            break; }
        case Build::Hexes: {
            int n = std::max(1, int((L - 8) / 22.5f)), rows = std::max(1, std::min(int(D / 26), 1 + int(L / 60)));
            for (int i = 0; i < n; i++) { float u = (i + .5f - n / 2.f) * 22.5f, mid = 1 - std::abs(u) / (L / 2); int k = std::max(1, int(rows * (.4f + mid * .9f) * rng.range(.5f, 1.1f) + .4f));
                for (int j = 0; j < k; j++) { float v = 11 + j * 26 + (i & 1 ? 13 : 0); if (v + 13 > D) break; bool on = rng.next() < .26f; d.put(405, u, v, 0, .96f, .96f, Near, 5); d.put(405, u, v, 0, .82f, .82f, Far, 6); if (on) d.put(405, u, v, 0, .42f, .42f, Near, 7); }
            }
            break; }
        default: break;
    }
}

} // namespace

void drawBuildBox(Pen& pen, Build build, CraftBox const& b, int thrift) {
    if (thrift > 2) return;
    // The outline keeps some air, the seam to the next field does not.
    float in = 5.4f, x0 = -b.w / 2 + (b.open & 8 ? in : 0), x1 = b.w / 2 - (b.open & 2 ? in : 0), y0 = -b.h / 2 + (b.open & 4 ? in : 0), y1 = b.h / 2 - (b.open & 1 ? in : 0);
    auto rng = Rng{uint64_t(int64_t(b.x) * 7919 + int64_t(b.y) * 104729 + int(build))};
    face({pen, b.x + (x0 + x1) / 2, b.y + (y0 + y1) / 2}, build, x1 - x0, y1 - y0, b, thrift > 0, rng);
}

// Along a side: the ends of a flat one tell whether a corner sticks out there. Slopes have no fields, so stone and drops follow them here.
void drawBuildSide(Pen& pen, Build build, Surface const& s, bool slope, bool first, bool last, float line, int thrift) {
    if (thrift > 1) return;
    auto rng = Rng{uint64_t(int64_t(s.x) * 7919 + int64_t(s.y) * 104729 + int(build) * 77)};
    Hand d {pen, s.x, s.y, 1, 5, std::atan2(-s.uy, s.ux)};
    float half = s.len / 2, in = line + 6;
    if (build == Build::Wire && !slope && s.len > in * 2 + 8 && s.thick >= 2 * in + 10) for (int e : {-1, 1}) { if (e < 0 ? first : last) d.bar(e * (half - line * .5f), -line * .5f, e * (half - in), -in, 1.3f, Main, 7); }
    if (!slope || s.len < 34) return;
    if (build == Build::Rock) for (float u = -half + rng.range(14, 22); u < half - 26;) {
        float a = rng.range(18, 40), deep = rng.range(7, 15), c = u + a * rng.range(.35f, .65f); a = std::min(a, half - 12 - u);
        d.quad({u, -3.4f}, {u + a, -3.4f}, {c + a * .14f, -3.4f - deep}, {c - a * .1f, -3.4f - deep * .8f}, rng.next() < .5f ? Texture : Detail, 4); u += a + rng.range(2, 12);
    }
    if (build == Build::Drops && s.ux > .3f) for (float u = -half + 16; u < half - 24;) {
        float a = rng.range(10, 17), l = rng.range(5, 15); d.rect(u + a / 2, -3 - l / 2, a, l, Texture, 4); d.disc(u + a / 2, -3 - l, a, a, Texture, 4); u += a;
    }
}

void drawBuildGrowth(Pen& pen, Build build, float x, float y, BuildSite const& s, int thrift) {
    if (thrift > 2 || s.deep < 14 || s.len < 12) return;
    auto rng = Rng{uint64_t(int64_t(x) * 7919 + int64_t(y) * 104729 + int(build) * 31)};
    grow({pen, x, y, 1, -3, s.up ? 0 : PI}, build, s, thrift > 0, rng);
}

} // namespace deco
