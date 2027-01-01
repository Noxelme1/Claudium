// The hand the composed drawings are made with: a place, a size, an angle and a side of its own.
#pragma once
#include "Pen.hpp"
#include <array>
#include <cmath>
#include <vector>

namespace deco {

using P = Pen::P;
inline constexpr float PI = 3.14159265f, DEG = PI / 180;

// Draws with a size, an angle and a side of its own.
struct Hand {
    Pen& pen; float x, y, k = 1; int z = 5; float a = 0; bool flip = false;
    P at(float u, float v) const { if (flip) u = -u; float c = std::cos(a), s = std::sin(a); return {x + (u * c + v * s) * k, y + (v * c - u * s) * k}; }
    float turn(float r) const { return a / DEG + (flip ? -r : r); }
    void put(int id, float u, float v, float r, float sx, float sy, int slot, int zo) const { if (std::min(sx, sy) * k < .012f) return; P p = at(u, v); pen.put(id, p.x, p.y, turn(r), sx * k, sy * k, slot, slot, z, zo); }
    void rect(float u, float v, float w, float h, int slot, int zo, float r = 0) const { put(916, u, v, r, w / 15, h / 15, slot, zo); }
    void disc(float u, float v, float dx, float dy, int slot, int zo, float r = 0) const { put(497, u, v, r, dx / 50, dy / 50, slot, zo); }
    void gem(float u, float v, float w, float h, int slot, int zo, float r = 0) const { put(53, u, v, r, w / 30, h / 30, slot, zo); }
    void light(float u, float v, float d, int slot, int zo) const { put(1886, u, v, 0, d / 60, d / 60, slot, zo); }
    void tri(P p, P q, P r, int slot, int zo) const {
        // A right angle needs one object, everything else two.
        for (int i = 0; i < 3; i++) {
            P l {q.x - p.x, q.y - p.y}, m {r.x - p.x, r.y - p.y}; float a_ = std::hypot(l.x, l.y), b = std::hypot(m.x, m.y);
            if (a_ > .4f && b > .4f && std::abs(l.x * m.x + l.y * m.y) < .02f * a_ * b) {
                P o = at(p.x, p.y), u = at(q.x, q.y), w = at(r.x, r.y);
                if ((u.x - o.x) * (w.y - o.y) - (u.y - o.y) * (w.x - o.x) > 0) std::swap(u, w);
                pen.put(693, (u.x + w.x) / 2, (u.y + w.y) / 2, -std::atan2(o.y - u.y, o.x - u.x) / DEG, std::hypot(u.x - o.x, u.y - o.y) / 30, std::hypot(w.x - o.x, w.y - o.y) / 30, slot, slot, z, zo);
                return;
            }
            P t = p; p = q; q = r; r = t;
        }
        pen.triangle(at(p.x, p.y), at(q.x, q.y), at(r.x, r.y), slot, z, zo);
    }
    void bar(float u0, float v0, float u1, float v1, float w, int slot, int zo) const { rect((u0 + u1) / 2, (v0 + v1) / 2, w, std::hypot(u1 - u0, v1 - v0), slot, zo, std::atan2(u1 - u0, v1 - v0) / DEG); }
    // A pointed shape that stands on (u,v) and looks into the direction r. lit: another colour on its left half.
    void spike(float u, float v, float w, float h, float r, int slot, int zo, int lit = -1) const {
        float c = std::cos(r * DEG), s = std::sin(r * DEG);
        auto q = [&](float a, float b) { return P{u + a * c + b * s, v + b * c - a * s}; };
        if (lit < 0) tri(q(-w / 2, 0), q(w / 2, 0), q(0, h), slot, zo);
        else { tri(q(-w / 2, 0), q(0, 0), q(0, h), lit, zo); tri(q(0, 0), q(w / 2, 0), q(0, h), slot, zo); }
    }
    // A crystal: a pointed bar with a lit side.
    void crystal(float u, float v, float w, float h, float r, int slot, int lit, int zo) const {
        float c = std::cos(r * DEG), s = std::sin(r * DEG), b = h * .72f;
        auto q = [&](float a, float e) { return P{u + a * c + e * s, v + e * c - a * s}; };
        // A silhouette or a tiny one: nobody sees the facets, one bar and one tip per colour do.
        if (slot == lit || h * k < 20) {
            auto part = [&](float a, float e, int col) { P m = q((a + e) / 2, b / 2); rect(m.x, m.y, e - a, b + .4f, col, zo, r); };
            if (slot == lit) { part(-w * .43f, w * .43f, slot); tri(q(-w * .43f, b), q(w * .43f, b), q(w * .06f, h), slot, zo); }
            else { part(-w * .43f, 0, lit); part(0, w * .43f, slot); tri(q(-w * .43f, b), q(0, b), q(0, h), lit, zo); tri(q(0, b), q(w * .43f, b), q(0, h), slot, zo); }
            return;
        }
        quad(q(-w * .32f, 0), q(-w / 2, b), q(-w * .08f, b), q(0, 0), lit, zo); quad(q(0, 0), q(-w * .08f, b), q(w / 2, b * .94f), q(w * .32f, 0), slot, zo);
        tri(q(-w / 2, b), q(-w * .08f, b), q(w * .06f, h), lit, zo); tri(q(-w * .08f, b), q(w / 2, b * .94f), q(w * .06f, h), slot, zo);
    }
    void quad(P p, P q, P r, P s, int slot, int zo) const { tri(p, q, r, slot, zo); tri(p, r, s, slot, zo); }
    // A line that changes its width, from w0 to w1.
    template <class F> void ribbon(int n, F&& at_, float w0, float w1, int slot, int zo, float bend = 1) const {
        // Small ones need fewer pieces to look round.
        float way = 0; P was = at_(0.f);
        for (int i = 1; i <= n; i++) { P p = at_(float(i) / n); way += std::hypot(p.x - was.x, p.y - was.y) * k; was = p; }
        n = std::clamp(int(std::ceil(way / 4.4f)), std::min(n, 2), n);
        std::vector<P> l, r;
        bool clear = slot == Shade || slot == Glow || slot == Light || slot == Haze;     // overlaps would show
        for (int i = 0; i <= n; i++) {
            float t = float(i) / n; P p = at_(t), b = at_(std::max(0.f, t - .02f)), f = at_(std::min(1.f, t + .02f));
            float d = std::max(.001f, std::hypot(f.x - b.x, f.y - b.y)), w = (w0 + (w1 - w0) * std::pow(t, bend)) / 2, nx = -(f.y - b.y) / d * w, ny = (f.x - b.x) / d * w;
            l.push_back({p.x + nx, p.y + ny}); r.push_back({p.x - nx, p.y - ny});
        }
        for (int i = 0; i < n; i++) {
            float a = std::hypot(l[i].x - r[i].x, l[i].y - r[i].y), b = std::hypot(l[i + 1].x - r[i + 1].x, l[i + 1].y - r[i + 1].y);
            // One bar does where the width hardly changes, only the wide ends need real corners.
            if (std::abs(a - b) * k > 1.5f + (a + b) * k * .05f) { quad(l[i], l[i + 1], r[i + 1], r[i], slot, zo); continue; }
            P p {(l[i].x + r[i].x) / 2, (l[i].y + r[i].y) / 2}, q {(l[i + 1].x + r[i + 1].x) / 2, (l[i + 1].y + r[i + 1].y) / 2}; float w = (a + b) / 2, len = std::hypot(q.x - p.x, q.y - p.y), more = clear ? 0 : std::min(w * .12f, len * .1f) + .2f;
            float ex = (q.x - p.x) / std::max(.01f, len) * more, ey = (q.y - p.y) / std::max(.01f, len) * more;
            bar(p.x - ex, p.y - ey, q.x + ex, q.y + ey, w, slot, zo);
            if (i && !clear && w * k > 5) disc(p.x, p.y, a * .99f, a * .99f, slot, zo);
        }
    }
    static auto spiral(float cx, float cy, float r0, float r1, float from, float to) { return [=](float t) { float r = r0 + (r1 - r0) * t, w = (from + (to - from) * t) * DEG; return P{cx + std::sin(w) * r, cy + std::cos(w) * r}; }; }
    static auto curve(P a, P b, P c) { return [=](float t) { float s = 1 - t; return P{a.x * s * s + b.x * 2 * s * t + c.x * t * t, a.y * s * s + b.y * 2 * s * t + c.y * t * t}; }; }
    void ring(float u, float v, float d, float w, int slot, int zo, int n = 20) const { ribbon(n, spiral(u, v, d / 2, d / 2, 0, 360), w, w, slot, zo); }
    // A tree of strokes.
    void branch(Rng& rng, float u, float v, float r, float l, float w, int depth, float spread, int slot, int zo) const {
        float r2 = r + rng.range(-14, 14), mx = u + std::sin(r * DEG) * l * .5f, my = v + std::cos(r * DEG) * l * .5f, ex = mx + std::sin(r2 * DEG) * l * .5f, ey = my + std::cos(r2 * DEG) * l * .5f;
        if (!depth) { bar(u, v, mx, my, w * .7f, slot, zo); bar(mx, my, ex, ey, w * .4f, slot, zo); return; }
        ribbon(2, curve({u, v}, {mx, my}, {ex, ey}), w, w * .62f, slot, zo);
        branch(rng, ex, ey, r2 - spread * rng.range(.6f, 1.1f), l * rng.range(.62f, .82f), w * .62f, depth - 1, spread, slot, zo);
        branch(rng, ex, ey, r2 + spread * rng.range(.6f, 1.1f), l * rng.range(.62f, .82f), w * .62f, depth - 1, spread, slot, zo);
    }
    // A wheel with teeth. hole: what is seen between its spokes.
    void wheel(float u, float v, float size, int teeth, int slot, int hole, int zo, float turn_ = 0) const {
        float r = size / 2, t = size * 2.1f / teeth;
        for (int i = 0; i < teeth; i++) { float q = turn_ + i * 360.f / teeth; rect(u + std::sin(q * DEG) * r * .94f, v + std::cos(q * DEG) * r * .94f, t * .62f, r * .22f, slot, zo, q); }
        disc(u, v, size * .88f, size * .88f, slot, zo); disc(u, v, size * .7f, size * .7f, hole, zo + 1);
        for (int i = 0; i < 3; i++) rect(u, v, size * .075f, size * .74f, slot, zo + 2, turn_ + i * 60.f + 12);
        disc(u, v, size * .26f, size * .26f, slot, zo + 2); disc(u, v, size * .11f, size * .11f, hole, zo + 3);
    }
    // A cut stone seen from the side, light from the upper left.
    void brilliant(float u, float v, float s, std::array<int, 5> c, int zo) const {
        auto q = [&](float a, float b) { return P{u + a * s, v + b * s}; };
        P g[] {q(-.5f, .13f), q(-.27f, .1f), q(0, .08f), q(.27f, .1f), q(.5f, .13f)}, t[] {q(-.3f, .36f), q(0, .38f), q(.3f, .36f)}, b = q(0, -.46f);
        tri(g[0], t[0], g[1], c[1], zo); tri(t[0], t[1], g[1], c[0], zo); tri(t[1], g[2], g[1], c[2], zo); tri(t[1], g[3], g[2], c[3], zo); tri(t[1], t[2], g[3], c[1], zo); tri(t[2], g[4], g[3], c[3], zo);
        tri(g[0], g[1], b, c[2], zo); tri(g[1], g[2], b, c[1], zo); tri(g[2], g[3], b, c[3], zo); tri(g[3], g[4], b, c[4], zo);
    }
    // Two upright posts, bars across and crosses between them.
    void lattice(float u, float v, float w, float h, float t, int slot, int zo) const {
        int n = std::max(1, int(h / w + .5f)); float o = h / n;
        for (int e : {-1, 1}) rect(u + e * (w - t) / 2, v + h / 2, t, h, slot, zo);
        for (int i = 0; i <= n; i++) rect(u, v + i * o, w, t * .8f, slot, zo);
        for (int i = 0; i < n; i++) for (int e : {-1, 1}) bar(u - e * (w - t) / 2, v + i * o, u + e * (w - t) / 2, v + (i + 1) * o, t * .7f, slot, zo);
    }
    void chain(float u, float v0, float v1, float w, int slot, int zo) const { float o = w * .95f; int i = 0; for (float v = std::min(v0, v1); v < std::max(v0, v1); v += o, i++) { if (i % 2) rect(u, v, w * .24f, w * 1.15f, slot, zo); else for (int e : {-1, 1}) { rect(u + e * w * .36f, v, w * .24f, w, slot, zo); rect(u, v + e * w * .42f, w * .9f, w * .24f, slot, zo); } } }
};

} // namespace deco
