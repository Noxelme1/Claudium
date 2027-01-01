// The way people decorate by hand: one large picture behind the level with one strong light, one drawing composed for a whole
// block instead of a pattern on every tile, black shapes close to the camera, and small ones that gather around the spikes.
#include "Pen.hpp"
#include <array>
#include <cmath>
#include <vector>

namespace deco {
namespace {

using P = Pen::P;
constexpr float PI = 3.14159265f, DEG = PI / 180;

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

// ---- one drawing for a whole block ----
// u and v from its middle, w and h its size.
void emblem(Hand const& d, Craft craft, float s, bool rich, Rng& rng) {       // about s wide and high
    float t = std::max(1.1f, s * .035f);
    auto spin = [&](int n, auto&& f, float from = 0) { for (int i = 0; i < n; i++) f(from + i * 360.f / n, i); };
    auto out = [](float r, float l) { return P{std::sin(r * DEG) * l, std::cos(r * DEG) * l}; };
    if (rich && craft != Craft::City) d.light(0, 0, s * 1.5f, Glow, 5);
    switch (craft) {
        case Craft::Tide:
            // A breaking wave that rolls into itself.
            d.ribbon(rich ? 22 : 13, Hand::spiral(-s * .02f, 0, s * .48f, s * .05f, 100, -430), s * .17f, 1, Shade, 6); d.ribbon(rich ? 22 : 13, Hand::spiral(-s * .02f, 0, s * .48f, s * .05f, 100, -430), t * 1.6f, .8f, Edge, 7);
            for (int i = 0; i < 4; i++) { auto p = out(-20 - i * 32.f, s * (.5f + .05f * (i % 2))); d.disc(p.x, p.y, s * .07f, s * .07f, Edge, 8); }
            break;
        case Craft::Abyss:
            // An eye that arms grow around.
            for (int e : {-1, 1}) for (int f : {-1, 1}) d.ribbon(8, Hand::spiral(e * s * .3f, f * s * .24f, s * .24f, s * .04f, e * 90.f + 180, e * 90.f + 180 - e * f * 380.f), s * .09f, .8f, f > 0 ? Texture : Shade, 6);
            d.disc(0, 0, s * .5f, s * .5f, Edge, 7); d.disc(0, 0, s * .5f - 2 * t, s * .5f - 2 * t, Fill, 8); d.disc(0, 0, s * .32f, s * .32f, Accent, 9); d.disc(0, 0, s * .1f, s * .27f, Fill, 10); d.disc(-s * .07f, s * .07f, s * .06f, s * .06f, Edge, 11);
            break;
        case Craft::Cave:
            // A geode, crystals grow towards its middle.
            spin(rich ? 9 : 6, [&](float r, int i) { auto p = out(r, s * .06f); d.crystal(p.x, p.y, s * .16f, s * (i % 2 ? .34f : .46f), r, i % 3 ? Shade : Texture, i % 2 ? Main : Edge, 6 + i % 2); }, rng.range(0, 40));
            d.gem(0, 0, s * .2f, s * .26f, Edge, 9); d.gem(0, 0, s * .1f, s * .15f, Accent, 10);
            break;
        case Craft::Dragon:
            // A half closed eye under scales.
            for (int e : {-1, 1}) { d.ribbon(6, Hand::curve({-s * .5f, 0}, {0, e * s * .42f}, {s * .5f, 0}), t, t, Edge, 8); d.ribbon(6, Hand::curve({-s * .46f, e * s * .1f}, {0, e * s * .56f}, {s * .46f, e * s * .1f}), t, t * .6f, Shade, 7); }
            d.disc(0, 0, s * .36f, s * .36f, Glow, 6); d.disc(0, 0, s * .33f, s * .33f, Accent, 7); d.disc(0, 0, s * .2f, s * .33f, Edge, 8); d.gem(0, 0, s * .1f, s * .4f, Fill, 9);
            if (rich) for (int i = -2; i <= 2; i++) d.spike(i * s * .17f, s * (.26f - .03f * i * i), s * .1f, s * .16f, i * 14.f, Main, 6, CapTop);
            break;
        case Craft::Jungle: {
            // A carved mask.
            float w = s * .7f;
            d.rect(0, 0, w, s * .9f, Shade, 6); d.rect(0, 0, w - 2 * t, s * .9f - 2 * t, Fill, 7);
            for (int e : {-1, 1}) { d.tri({e * w * .08f, s * .06f}, {e * w * .42f, s * .24f}, {e * w * .42f, s * .03f}, Edge, 8); d.disc(e * w * .29f, s * .09f, s * .07f, s * .07f, Fill, 9); d.rect(e * w * .5f, 0, t * 2, s * .5f, Texture, 8); d.ribbon(3, Hand::curve({e * w * .1f, s * .3f}, {e * w * .3f, s * .4f}, {e * w * .5f, s * .5f}), s * .07f, 1, Accent, 9); }
            d.rect(0, -s * .06f, s * .07f, s * .22f, Texture, 8); d.rect(0, -s * .28f, w * .72f, s * .2f, Edge, 8); d.rect(0, -s * .28f, w * .72f - 2 * t, s * .2f - 2 * t, Fill, 9);
            for (int i = 0; i < 5; i++) d.spike((i - 2) * w * .14f, i % 2 ? -s * .37f : -s * .19f, w * .13f, s * .13f, i % 2 ? 0 : 180, Edge, 10);
            break; }
        case Craft::Eclipse:
            // The hidden sun with long and short rays.
            spin(rich ? 16 : 8, [&](float r, int i) { auto p = out(r, s * .27f); d.spike(p.x, p.y, s * .07f, s * (i % 4 == 0 ? .3f : i % 2 ? .1f : .17f), r, i % 4 ? Texture : Edge, 6); });
            d.disc(0, 0, s * .5f, s * .5f, Edge, 7); d.disc(0, 0, s * .5f - 2 * t, s * .5f - 2 * t, Fill, 8); d.disc(-s * .05f, 0, s * .34f, s * .34f, Accent, 9); d.disc(s * .03f, s * .02f, s * .33f, s * .33f, Fill, 10);
            break;
        case Craft::Lava: {
            // The crust breaks open.
            spin(rich ? 6 : 4, [&](float r, int) {
                auto p = out(r, s * .24f), q = out(r + rng.range(-26, 26), s * rng.range(.44f, .6f)); float m = rng.range(-14, 14);
                auto way = [=](float t) { float z = t < .5f ? t * 2 : t * 2 - 1; P k {p.x + m * .2f, p.y - m * .2f}; return t < .5f ? P{k.x * z, k.y * z} : P{k.x + (q.x - k.x) * z, k.y + (q.y - k.y) * z}; };
                d.ribbon(4, way, s * .11f, 1.2f, Main, 6); d.ribbon(4, way, s * .055f, .6f, Edge, 7);
            }, rng.range(0, 60));
            d.gem(0, 0, s * .24f, s * .3f, Edge, 8, 20); d.gem(0, 0, s * .14f, s * .2f, Accent, 9, 20);
            break; }
        case Craft::Ice:
            // A snow crystal.
            spin(6, [&](float r, int) {
                auto p = out(r, s * .5f); d.bar(0, 0, p.x, p.y, t, Edge, 7);
                for (float l : {.2f, .34f}) for (int e : {-1, 1}) { auto q = out(r, s * l), g = out(r + e * 58.f, s * (.42f - l) * .8f); d.bar(q.x, q.y, q.x + g.x, q.y + g.y, t * .8f, l < .3f ? Texture : Edge, 7); }
            });
            d.put(405, 0, 0, 0, s * .22f / 30, s * .22f / 30, Edge, 8); d.put(405, 0, 0, 0, s * .13f / 30, s * .13f / 30, Fill, 9);
            break;
        case Craft::Storm: {
            // A bolt that splits.
            P b[] {{s * .14f, s * .5f}, {-s * .16f, s * .02f}, {s * .06f, s * .06f}, {-s * .12f, -s * .5f}, {s * .22f, s * .14f}, {0, s * .1f}};
            d.ring(0, 0, s * .86f, t, Shade, 6, 14);
            for (int i = 0; i < 2; i++) { int c = i ? Edge : Main; float g = i ? 0 : 2; auto m = [&](P p) { return P{p.x + g, p.y - g}; }; d.tri(m(b[0]), m(b[1]), m(b[5]), c, 7 + i); d.tri(m(b[1]), m(b[2]), m(b[5]), c, 7 + i); d.tri(m(b[2]), m(b[4]), m(b[5]), c, 7 + i); d.tri(m(b[2]), m(b[3]), m(b[4]), c, 7 + i); }
            for (int e : {-1, 1}) d.ribbon(4, Hand::spiral(0, 0, s * .33f, s * .33f, e * 90.f - 34, e * 90.f + 34), 1, t * 1.5f, Texture, 7);
            break; }
        case Craft::Relic:
            // A stone disc with the marks of a calendar.
            d.disc(0, 0, s, s, Edge, 6); d.disc(0, 0, s - 2 * t, s - 2 * t, Fill, 7); d.disc(0, 0, s * .7f, s * .7f, Shade, 8); d.disc(0, 0, s * .7f - 2 * t, s * .7f - 2 * t, Fill, 9);
            spin(rich ? 12 : 8, [&](float r, int i) { auto p = out(r, s * .425f); if (i % 3) d.rect(p.x, p.y, s * .05f, s * .08f, Texture, 9, r); else d.gem(p.x, p.y, s * .09f, s * .11f, Edge, 9, r); });
            spin(4, [&](float r, int) { auto p = out(r, s * .14f); d.spike(p.x, p.y, s * .13f, s * .17f, r, Texture, 10, Main); });
            d.disc(0, 0, s * .26f, s * .26f, Edge, 11); d.disc(0, 0, s * .26f - 2 * t, s * .26f - 2 * t, Fill, 12); d.gem(0, 0, s * .1f, s * .13f, Accent, 13);
            break;
        case Craft::Space: {
            // A planet on its way.
            for (int i = 0; i < 2; i++) { float r = (i ? 62 : -28) * DEG, w = s * (i ? .5f : .49f), h = s * .17f; d.ribbon(rich ? 18 : 12, [=](float q) { float p = q * 2 * PI, x = std::cos(p) * w, y = std::sin(p) * h; return P{x * std::cos(r) + y * std::sin(r), y * std::cos(r) - x * std::sin(r)}; }, t * .8f, t * .8f, i ? Shade : Texture, 6); }
            d.disc(0, 0, s * .36f, s * .36f, Edge, 7); d.disc(0, 0, s * .36f - 2 * t, s * .36f - 2 * t, Detail, 8); d.disc(s * .04f, -s * .03f, s * .27f, s * .27f, Fill, 9); d.disc(s * .43f, s * .23f, s * .08f, s * .08f, Accent, 9);
            break; }
        case Craft::Furnace: {
            // A clock whose dial is a wheel.
            d.wheel(0, 0, s, 12, Edge, Fill, 6); d.disc(0, 0, s * .6f, s * .6f, Main, 10); d.disc(0, 0, s * .6f - 2 * t, s * .6f - 2 * t, Fill, 11);
            spin(rich ? 12 : 4, [&](float r, int i) { auto p = out(r, s * .235f); d.rect(p.x, p.y, t * .7f, s * (i % 3 && rich ? .035f : .07f), i % 3 && rich ? int(Texture) : int(Edge), 12, r); });
            for (int i = 0; i < 2; i++) { float r = i ? 122 : -52, l = s * (i ? .2f : .14f); auto p = out(r, l * .42f); d.gem(p.x, p.y, t * 1.7f, l * 1.25f, i ? Edge : Accent, 13, r); }
            d.disc(0, 0, s * .08f, s * .08f, Edge, 14);
            break; }
        case Craft::Circuit:
            // A chip, its lines leave it straight and then turn away.
            for (int k = 0; k < 4; k++) {
                float q = k * 90.f; auto at_ = [&](float u, float v) { return P{u * std::cos(q * DEG) + v * std::sin(q * DEG), v * std::cos(q * DEG) - u * std::sin(q * DEG)}; };
                for (int j = -1; j <= 1; j++) {
                    P a = at_(j * s * .13f, s * .22f), b = at_(j * s * .13f, s * (j ? .33f : .48f)), c = at_(j * s * .25f, s * .45f); int slot = (k + j) % 2 ? Main : Accent;
                    d.bar(a.x, a.y, b.x, b.y, t, slot, 6); if (j) d.bar(b.x, b.y, c.x, c.y, t, slot, 6);
                    P e = j ? c : b; d.disc(e.x, e.y, s * .085f, s * .085f, slot, 7); d.disc(e.x, e.y, s * .04f, s * .04f, Fill, 8);
                }
            }
            d.rect(0, 0, s * .5f, s * .5f, Edge, 7); d.rect(0, 0, s * .5f - 2 * t, s * .5f - 2 * t, Fill, 8); d.rect(0, 0, s * .3f, s * .3f, Texture, 9); d.rect(0, 0, s * .3f - 2 * t, s * .3f - 2 * t, Fill, 10); d.rect(0, 0, s * .13f, s * .13f, Accent, 11);
            for (int e : {-1, 1}) for (int f : {-1, 1}) if (rich) d.rect(e * s * .19f, f * s * .19f, s * .035f, s * .035f, Texture, 9);
            break;
        case Craft::Gem:
            // A cut stone, one side in the light.
            d.brilliant(0, 0, s, {Edge, Main, Texture, Detail, Far}, 6);
            for (int i = 0; i < 2; i++) { float u = i ? s * .4f : -s * .34f, v = i ? -s * .2f : s * .32f, l = s * (i ? .2f : .32f); d.gem(u, v, l * .16f, l, Edge, 8); d.gem(u, v, l, l * .16f, Edge, 8); }
            break;
        case Craft::Midnight:
            // A throwing star inside a frame that stands on its corner.
            for (int i = 0; i < 2; i++) { d.gem(0, 0, s - i * t * 2.8f, s - i * t * 2.8f, i ? Fill : Texture, 6 + i); }
            spin(4, [&](float r, int) { auto p = out(r + 45, s * .05f); d.spike(p.x, p.y, s * .1f, s * .2f, r + 45, Texture, 8); });
            spin(4, [&](float r, int) { auto p = out(r, s * .04f); d.spike(p.x, p.y, s * .17f, s * .41f, r, Main, 9, Edge); });
            d.disc(0, 0, s * .16f, s * .16f, Fill, 10); d.disc(0, 0, s * .08f, s * .08f, Accent, 11);
            break;
        case Craft::Flat:
            for (int i = 0; i < 4; i++) { float k = s * std::array{.92f, .92f, .92f, .34f}[i] - std::array{0.f, 9.f, 13.f, 0.f}[i]; d.gem(0, 0, k, k, std::array<int, 4>{Frame, Edge, Texture, Accent}[i], 6 + i); }
            break;
        default: break;
    }
}

// What fills the space next to it.
void filler(Hand const& d, Craft craft, float w, float h, Rng& rng) {
    float t = 1.2f;
    switch (craft) {
        case Craft::Tide: for (int i = 0; i < 3; i++) { float v = h * (-.26f + i * .24f), l = w * (1 - i * .16f); d.ribbon(6, [=](float q) { return P{(q - .5f) * l, v + std::sin(q * 9 + i) * h * .05f}; }, 1, i ? t : t * 1.6f, i == 2 ? Edge : i ? Texture : Shade, 6); } break;
        case Craft::Abyss: for (int i = 0; i < 3; i++) { float u = (i - 1) * w * .3f, l = h * rng.range(.5f, .85f), s = rng.range(-1, 1) * w * .16f; d.ribbon(3, [=](float q) { return P{u + std::sin(q * 5 + i) * w * .05f + s * q, -h / 2 + q * l}; }, w * .09f, .6f, i % 2 ? Texture : Shade, 6); d.disc(u + s, -h / 2 + l + 3, 3, 3, Edge, 7); } break;
        case Craft::Cave: for (int i = 0; i < 3; i++) { float r = (i - 1) * 26 + rng.range(-7, 7); d.crystal((i - 1) * w * .2f, -h * .5f, w * .2f, h * (i == 1 ? .74f : .5f), r, Shade, Texture, 6); } break;
        case Craft::Dragon: for (int i = 0; i < 3; i++) { float u = (i - 1) * w * .24f; d.ribbon(5, Hand::curve({u + w * .14f, h * .36f}, {u + w * .06f, 0}, {u - w * .18f, -h * .36f}), h * .09f, .5f, Main, 6); d.ribbon(5, Hand::curve({u + w * .14f, h * .36f}, {u + w * .06f, 0}, {u - w * .18f, -h * .36f}), h * .035f, .4f, Edge, 7); } break;
        case Craft::Jungle: { d.ribbon(5, Hand::curve({-w * .1f, -h / 2}, {w * .1f, 0}, {0, h * .42f}), 2.4f, .8f, Texture, 6); for (int i = 0; i < 5; i++) { float v = h * (-.34f + i * .15f), e = i % 2 ? 1.f : -1.f, l = std::min(w * .42f, h * .3f); d.disc(e * l * .5f, v + l * .16f, l, l * .36f, i % 3 ? Shade : CapDark, 7, -e * 26); d.bar(0, v, e * l * .85f, v + l * .32f, .9f, Edge, 8); } break; }
        case Craft::Eclipse: for (int i = -1; i <= 1; i++) { float s = std::min(w * .3f, h * .46f) * (i ? .6f : 1); d.gem(i * w * .3f, 0, s * .6f, s, Texture, 6); d.gem(i * w * .3f, 0, s * .6f - 2 * t, s - 2.6f * t, Fill, 7); d.gem(i * w * .3f, 0, s * .16f, s * .3f, Edge, 8); } break;
        case Craft::Lava: { float a = rng.range(-.3f, .3f) * h, b = rng.range(-.3f, .3f) * h; auto way = [=](float q) { return P{(q - .5f) * w, q < .35f ? a * q / .35f : q < .65f ? a + (b - a) * (q - .35f) / .3f : b * (1 - q) / .35f}; }; d.ribbon(6, way, h * .06f, 1, Main, 6); d.ribbon(6, way, h * .025f, .5f, Edge, 7); d.ribbon(3, [=](float q) { return P{(-.15f + q * .1f) * w, a + (h * .4f - a) * q * .8f}; }, h * .04f, .6f, Main, 6); break; }
        case Craft::Ice: for (int i = 0; i < 3; i++) { float u = (i - 1) * w * .3f, l = rng.range(.3f, .7f) * h; d.bar(u - l * .2f, h * .42f, u + l * .1f, h * .42f - l, t, Texture, 6); d.bar(u - l * .02f, h * .42f - l * .4f, u + l * .24f, h * .42f - l * .62f, t * .7f, Edge, 6); } break;
        case Craft::Storm: for (int i = 0; i < 3; i++) { float v = (i - 1) * h * .24f, l = w * (.9f - .22f * std::abs(i - 1)); d.quad({-l / 2, v}, {-l * .1f, v + h * .055f}, {l / 2, v}, {l * .1f, v - h * .055f}, i == 1 ? Edge : Shade, 6); } break;
        case Craft::Relic: {
            // A line that winds inwards.
            float s = std::min({w * .84f, h * .72f, 40.f}) / 2;
            P l[] {{-s, -s}, {-s, s}, {s, s}, {s, -s * .55f}, {-s * .45f, -s * .55f}, {-s * .45f, s * .42f}, {s * .4f, s * .42f}, {s * .4f, -s * .05f}};
            for (int i = 0; i < 7; i++) { float m = .9f; P p = l[i], q = l[i + 1]; if (p.x == q.x) d.rect(p.x, (p.y + q.y) / 2, 1.8f, std::abs(p.y - q.y) + 2 * m, i > 4 ? Edge : Texture, 6); else d.rect((p.x + q.x) / 2, p.y, std::abs(p.x - q.x) + 2 * m, 1.8f, i > 4 ? Edge : Texture, 6); }
            break; }
        case Craft::Space: { P last {-w * .42f, rng.range(-.3f, .3f) * h}; for (int i = 0; i < 4; i++) { P p {(-.42f + .28f * i) * w, i ? rng.range(-.36f, .36f) * h : last.y}; if (i) d.bar(last.x, last.y, p.x, p.y, .9f, Shade, 6); d.gem(p.x, p.y, i % 2 ? 4 : 7, i % 2 ? 4 : 7, Edge, 7); if (i % 2 == 0) { d.gem(p.x, p.y, 2, 14, Edge, 7); d.gem(p.x, p.y, 14, 2, Edge, 7); } last = p; } break; }
        case Craft::Furnace: {
            float v = std::min(h * .34f, 15.f); int n = std::max(1, int(w / (v * 2) + .5f)); float o = w / n;
            for (int e : {-1, 1}) d.rect(0, e * v, w, 2.2f, Texture, 7);
            for (int i = 0; i < n; i++) { float u = -w / 2 + i * o, k = i % 2 ? -v : v; d.bar(u, -k, u + o, k, 1.6f, Shade, 6); }
            for (int i = 0; i <= n; i++) d.disc(-w / 2 + i * o, i % 2 ? v : -v, 4, 4, Edge, 8);
            break; }
        case Craft::Circuit: for (int i = 0; i < 3; i++) {
            float v = (i - 1) * h * .24f, e = (i - 1) * h * .1f + h * .06f, a = w * (-.02f + .12f * i); int c = i == 1 ? Main : Texture;
            d.bar(-w / 2, v, a, v, t, c, 6); d.bar(a, v, a + h * .14f, v + e, t, c, 6); d.bar(a + h * .14f, v + e, w * .4f, v + e, t, c, 6); d.disc(w * .4f, v + e, 5, 5, i == 1 ? Accent : c, 7); d.disc(w * .4f, v + e, 2.2f, 2.2f, Fill, 8);
        } break;
        case Craft::Gem: { int n = std::max(2, int(w / (h * .42f))); float o = w / n, v = h * .3f; for (int i = 0; i < n; i++) { float u = -w / 2 + i * o, k = 1 - .18f * i; bool up = i % 2; d.tri({u, up ? v * k : -v * k}, {u + o, up ? v * k : -v * k}, {u + o / 2, up ? -v * k : v * k}, up ? Detail : Texture, 6); d.tri({u + o / 2, up ? v * k : -v * k}, {u + o, up ? v * k : -v * k}, {u + o / 2, up ? -v * k : v * k}, up ? Far : Detail, 7); } break; }
        case Craft::Midnight: for (int i = 0; i < 3; i++) { float u = -w * .32f + i * w * .27f, k = std::min(h * .36f, w * .3f) * (1 - i * .22f); for (int e : {-1, 1}) d.bar(u, 0, u + k * .8f, e * k, 3.4f - i * .8f, i == 0 ? Main : i == 1 ? Texture : Shade, 6); } break;
        default: break;
    }
}

void house(Pen& pen, CraftBox const& b, Rng& rng) {
    // Windows behind which somebody is still awake, a cornice, one neon sign.
    Hand d {pen, b.x, b.y};
    int nx = std::max(1, int(b.w / 15)), ny = std::max(1, int((b.h - 6) / 18));
    float sx = b.w / nx, sy = (b.h - 6) / ny;
    int sign = ny > 2 && nx > 5 ? 1 + rng.pick(ny - 2) : -1, from = nx / 2 - 2;
    for (int j = 0; j < ny; j++) for (int i = 0; i < nx; i++) {
        if (j == sign && i >= from && i < from + 4) continue;
        float u = -b.w / 2 + (i + .5f) * sx, v = b.h / 2 - 6 - (j + .5f) * sy, r = rng.next();
        int c = r < .28f ? Accent : r < .36f ? Edge : Texture;
        d.rect(u, v, 7.5f, 10.5f, c, 6); if (c == Texture) d.rect(u, v, 5.9f, 8.9f, Fill, 7); else { d.rect(u, v, .9f, 10.5f, Fill, 7); if (rng.next() < .4f) d.rect(u, v + 3, 7.5f, 4.5f, Main, 6); if (r < .1f) d.light(u, v, 34, Glow, 5); }
        d.rect(u, v - 6.4f, 9.6f, 1.2f, Shade, 7);
    }
    if (sign >= 0) {
        float u = -b.w / 2 + (from + 2) * sx, v = b.h / 2 - 6 - (sign + .5f) * sy, w = 4 * sx - 5;
        d.light(u, v, w * 1.7f, Glow, 5); d.rect(u, v, w, 13, Edge, 8); d.rect(u, v, w - 2.4f, 10.6f, Fill, 9);
        for (int i = 0; i < 4; i++) d.rect(u - w * .33f + i * w * .22f, v, i % 2 ? w * .09f : w * .15f, i % 3 ? 5 : 1.8f, i % 2 ? Accent : Edge, 10);
    }
    if (b.open & 1) { d.rect(0, b.h / 2 - 4.5f, b.w, 1.4f, Shade, 7); for (int i = 0; i < nx; i++) d.rect(-b.w / 2 + (i + .5f) * sx, b.h / 2 - 7, 3, 3.6f, Shade, 7); }
}

// Openings in a thick wall: the light falls in from the upper left, so the wall is seen on the right and below.
void niches(Pen& pen, CraftBox const& b) {
    Hand d {pen, b.x, b.y};
    if (std::min(b.w, b.h) < 28) return;
    if (b.h < 40) { int n = std::max(1, int(b.w / 60)); for (int i = 0; i < n; i++) { float u = (i + .5f - n / 2.f) * b.w / n, w = std::min(b.w / n - 18, 34.f); if (w > 8) { d.rect(u, 0, w, 8, Edge, 6); d.rect(u - .8f, .8f, w - 1.6f, 6.4f, Frame, 7); d.rect(u - 2, -1.4f, w - 5, 2.4f, Detail, 8); } else d.gem(u, 0, 9, 9, Detail, 6); } return; }
    float h = std::min(b.h - 22, 74.f), w = std::min(h * .56f, 30.f); int n = std::max(1, int(b.w / (w + 24))), rows = std::max(1, int(b.h / (h + 26)));
    for (int j = 0; j < rows; j++) for (int i = 0; i < n; i++) {
        float u = (i + .5f - n / 2.f) * b.w / n, v = (j + .5f - rows / 2.f) * b.h / rows - h / 2;
        auto arch = [&](float x, float y, float a, float e, int slot, int zo) { d.rect(x, y + (e - a / 2) / 2, a, e - a / 2, slot, zo); d.disc(x, y + e - a / 2, a, a, slot, zo); };
        arch(u, v, w + 3, h + 1.5f, Edge, 6); arch(u - .7f, v, w + 1.6f, h + .8f, Detail, 7); arch(u - w * .1f, v + 3, w * .8f, h - 3, Frame, 8); d.rect(u, v - 1.6f, w + 9, 3.2f, CapTop, 9); d.rect(u, v - 3.8f, w + 5, 1.4f, Shade, 9);
    }
}

// Rock, ice and scales, or plates that somebody bolted together.
bool grown(Craft c) { return c == Craft::Tide || c == Craft::Abyss || c == Craft::Cave || c == Craft::Dragon || c == Craft::Jungle || c == Craft::Lava || c == Craft::Ice || c == Craft::Gem; }

// A stone with a lit upper edge. (u,v) is its upper left corner, it reaches down.
void stone(Hand const& d, float u, float v, float w, float h, Rng& rng, int zo, bool bright) {
    float a = rng.range(.04f, .2f) * w, b = rng.range(.04f, .2f) * w, l = rng.range(.0f, .16f) * h;
    P p {u + a * .3f, v}, q {u + w - b * .3f, v}, r {u + w - b, v - h + l}, t {u + a, v - h};
    d.quad(p, q, r, t, bright ? Texture : Detail, zo);
    d.quad(p, q, {q.x - w * .1f, v - h * .2f}, {p.x + w * .16f, v - h * .26f}, bright ? Main : Texture, zo + 1);
    if (h > 9 && rng.next() < .4f) d.bar(u + w * .55f, v - h * .3f, u + w * rng.range(.35f, .65f), v - h * .8f, .8f, Fill, zo + 1);
}

// What a block of the smallest size looks like. w and h: the room inside its outline.
void mini(Hand const& d, Craft craft, float w, float h, int kind, bool thrift, Rng& rng) {
    float s = std::min(w, h);
    auto bracket = [&](float l, float t, int slot) { for (int e : {-1, 1}) for (int f : {-1, 1}) { d.rect(e * (w / 2 - l / 2), f * (h / 2 - t / 2), l, t, slot, 8); d.rect(e * (w / 2 - t / 2), f * (h / 2 - l / 2), t, l, slot, 8); } };
    if (thrift) kind = 0;
    switch (kind % 5) {
        case 0: emblem(d, craft, s * .96f, false, rng); if (w > h * 1.25f) for (int e : {-1, 1}) d.rect(e * (w / 2 - 1.6f), 0, 1.6f, h * .6f, Texture, 6); break;
        case 1: {
            // Four pieces around a jewel.
            if (grown(craft)) { float a = rng.range(.38f, .62f) * w, b = rng.range(.38f, .62f) * w; stone(d, -w / 2, h / 2, a, h * .47f, rng, 6, true); stone(d, -w / 2 + a + 1.2f, h / 2, w - a - 1.2f, h * .47f, rng, 6, false); stone(d, -w / 2, -h * .03f, b, h * .47f, rng, 6, false); stone(d, -w / 2 + b + 1.2f, -h * .03f, w - b - 1.2f, h * .47f, rng, 6, true); }
            else { P c {0, 0}, a {-w / 2, h / 2}, b {w / 2, h / 2}, e {w / 2, -h / 2}, f {-w / 2, -h / 2}; d.tri(a, b, c, Main, 6); d.tri(b, e, c, Detail, 6); d.tri(e, f, c, Shade, 6); d.tri(f, a, c, Texture, 6); d.rect(0, 0, w * .52f, h * .52f, Fill, 7); }
            d.gem(0, 0, s * .46f, s * .46f, Fill, 9); d.gem(0, 0, s * .34f, s * .34f, Edge, 10); d.gem(0, 0, s * .2f, s * .2f, Accent, 11);
            break; }
        case 2: for (int e : {-1, 1}) { Hand f = d; P o = d.at(e * w * .26f, 0); f.x = o.x; f.y = o.y; f.flip = e < 0; auto same = rng; filler(f, craft, w * .46f, h * .92f, same); } d.rect(0, 0, 1.8f, h * .8f, Edge, 9); d.gem(0, 0, 6, 6, Edge, 9); d.gem(0, 0, 3, 3, Fill, 10); break;
        case 3: bracket(s * .3f, 1.6f, Edge); d.gem(0, 0, s * .86f, s * .86f, Texture, 5); d.gem(0, 0, s * .74f, s * .74f, Fill, 6); emblem(d, craft, s * .56f, false, rng); break;
        default: bracket(s * .2f, 1.4f, Texture); filler(d, craft, w * .84f, h * .84f, rng); break;
    }
}

// A large face put together from fields, each with something else in it.
void fields(Hand const& d, Craft craft, float x0, float y0, float x1, float y1, int depth, bool& main, Rng& rng) {
    float w = x1 - x0, h = y1 - y0, m = std::min(w, h);
    if (depth && std::max(w, h) > 62 && (std::max(w, h) > 120 || rng.next() < .8f)) {
        float q = rng.next() < .5f ? .36f : .64f, g = 3;
        bool first = q > .5f;
        for (int i = 0; i < 2; i++) { bool a = (i == 0) == first; if (w >= h) { float c = x0 + w * q; if (a) fields(d, craft, x0, y0, c - g, y1, depth - 1, main, rng); else fields(d, craft, c + g, y0, x1, y1, depth - 1, main, rng); } else { float c = y0 + h * q; if (a) fields(d, craft, x0, y0, x1, c - g, depth - 1, main, rng); else fields(d, craft, x0, c + g, x1, y1, depth - 1, main, rng); } }
        return;
    }
    if (m < 9) return;
    Hand f = d; P c = d.at((x0 + x1) / 2, (y0 + y1) / 2); f.x = c.x; f.y = c.y;
    bool rock = grown(craft);
    // Sunk into the block: dark above and on the left, a light line below and on the right.
    if (!rock) { f.rect(0, 0, w, h, Shade, 5); f.rect(-.6f, .6f, w - 1.2f, h - 1.2f, Frame, 6); f.rect(-.3f, -.3f, w - 3, h - 3, Fill, 6); }
    int kind = !main && m > 26 ? 0 : rng.pick(4);
    if (kind == 0 && m > 24) { emblem(f, craft, std::min(m * .82f, 84.f), !main && m > 40, rng); if (!main && w > m * 1.6f) for (int e : {-1, 1}) f.rect(e * (w / 2 - 5), 0, 2, h * .56f, Texture, 7); main = true; }
    else if (kind == 1 && !rock) { bool up = h > w; int n = std::max(2, int((up ? h : w) / 9)); float o = ((up ? h : w) - 8) / n; f.put(1011, 0, 0, up ? 0 : 90, (up ? w : h) / 32, (up ? h : w) / 34, Glow, 6); for (int i = 0; i < n; i++) f.rect(up ? 0 : (i + .5f - n / 2.f) * o, up ? (i + .5f - n / 2.f) * o : 0, up ? w - 8 : 3, up ? 3 : h - 8, i % 3 == 1 ? Main : Texture, 7); }
    else if (rock && kind == 2) { int n = std::max(1, int(w / 26)), k = std::max(1, int(h / 18)); for (int j = 0; j < k; j++) { float u = -w / 2; for (int i = 0; i < n; i++) { float b = w / n * (i == n - 1 ? 1 : rng.range(.75f, 1.2f)); b = std::min(b, w / 2 - u); if (b > 5) stone(f, u + .8f, h / 2 - j * h / k - .8f, b - 1.6f, h / k - 1.6f, rng, 6, rng.next() < .4f); u += b; } } }
    else if (w > 14 && h > 12) { if (w > 46) for (int e : {-1, 1}) { Hand g = f; P o = f.at(e * w * .25f, 0); g.x = o.x; g.y = o.y; g.flip = e < 0; auto same = rng; filler(g, craft, w * .42f, std::min(h - 8, 60.f), same); } else filler(f, craft, w - 8, std::min(h - 8, 60.f), rng); }
}

// Grows out of an edge: v points away from the block.
void growth(Hand const& d, Craft craft, float u, float l, Rng& rng, bool hangs) {
    float r = rng.range(-16, 16);
    switch (craft) {
        case Craft::Tide: d.ribbon(3, Hand::curve({u, -1}, {u + l * .3f, l * .5f}, {u - l * .2f, l}), l * .3f, 1, Texture, 1); d.disc(u - l * .2f, l, l * .26f, l * .26f, Edge, 2); break;
        case Craft::Abyss: d.ribbon(3, Hand::spiral(u + l * .22f, l * .62f, l * .5f, l * .14f, -110, 130), l * .26f, .8f, Texture, 1); break;
        case Craft::Cave: case Craft::Gem: d.crystal(u, -1, l * .42f, l * 1.1f, r, Shade, Main, 1); d.crystal(u + l * .3f, -1, l * .3f, l * .66f, r + 24, Detail, Texture, 1); break;
        case Craft::Dragon: d.ribbon(4, Hand::curve({u, -1}, {u + l * .36f, l * .6f}, {u - l * .16f, l * 1.1f}), l * .46f, .5f, Texture, 1); break;
        case Craft::Jungle: if (hangs) { float k = l * 1.5f; d.ribbon(3, Hand::curve({u, 0}, {u + r * .2f, k * .5f}, {u, k}), 1.4f, 1, Shade, 1); for (int i = 1; i < 4; i++) d.disc(u + (i % 2 ? 3.4f : -3.4f), k * i / 3.4f, 4, 7.5f, i % 2 ? Texture : Main, 2, i % 2 ? 46 : -46); } else for (int e : {-1, 1}) d.disc(u + e * l * .28f, l * .3f, l * .32f, l * .8f, e > 0 ? Texture : Main, 1, e * 34.f); break;
        case Craft::Eclipse: d.spike(u, -1, l * .4f, l * 1.2f, r, Shade, 1, Texture); d.spike(u + l * .4f, -1, l * .28f, l * .7f, r + 18, Frame, 1); break;
        case Craft::Lava: d.spike(u, -1, l * .8f, l, r, Frame, 1); d.spike(u - l * .1f, -1, l * .4f, l * .7f, r, Shade, 2); break;
        case Craft::Ice: for (int i = 0; i < 3; i++) d.spike(u + (i - 1) * l * .3f, -1, l * .28f, l * (i == 1 ? 1.25f : .7f), 0, Texture, 1, Edge); break;
        case Craft::Storm: { float k = l * .5f; d.bar(u, -1, u + k * .3f, k, 1.8f, Main, 1); d.bar(u + k * .3f, k, u - k * .2f, k * 1.3f, 1.5f, Main, 1); d.bar(u - k * .2f, k * 1.3f, u + k * .2f, k * 2.3f, 1, Shade, 1); break; }
        case Craft::Relic: d.rect(u, l * .3f, l * .8f, l * .7f, Shade, 1); d.rect(u, l * .22f, l * .8f - 2, l * .6f, Fill, 2); d.rect(u, l * .75f, l * .4f, l * .4f, Shade, 1); break;
        case Craft::Space: d.rect(u, l * .4f, 1.6f, l, Texture, 1); d.rect(u, l * .55f, l * .7f, 1.4f, Main, 1); d.rect(u, l * .25f, l * .5f, l * .5f, Detail, 1); d.rect(u, l * .9f, l * .36f, 1.4f, Main, 1); break;
        case Craft::City: if (hangs) { d.rect(u, l * .35f, l * .9f, l * .7f, Shade, 1); d.rect(u, l * .32f, l * .9f - 1.8f, l * .7f - 1.6f, Fill, 2); for (int i = 0; i < 3; i++) d.rect(u, l * (.14f + i * .19f), l * .56f, 1, Texture, 3); } else { d.rect(u, l * .4f, 1.4f, l, Shade, 1); d.rect(u, l * .8f, l * .6f, 1.2f, Shade, 1); } break;
        case Craft::Furnace: if (rng.next() < .5f) { d.rect(u, l * .4f, l * .42f, l * .9f, Shade, 1); d.rect(u - l * .08f, l * .4f, l * .12f, l * .9f, Main, 2); d.rect(u, l * .86f, l * .68f, l * .22f, Texture, 3); } else { d.disc(u, 0, l * 1.1f, l * 1.1f, Shade, 1); d.disc(u, 0, l * .7f, l * .7f, Fill, 2); d.disc(u, 0, l * .34f, l * .34f, Main, 3); } break;
        case Craft::Circuit: for (int i = 0; i < 3; i++) { d.rect(u + (i - 1) * 4.4f, l * .3f, 1.8f, l * (i == 1 ? .9f : .6f), Texture, 1); d.rect(u + (i - 1) * 4.4f, l * (i == 1 ? .75f : .58f), 2.8f, 2.8f, i == 1 ? Accent : Main, 2); } break;
        case Craft::Midnight: d.spike(u, -1, l * .42f, l * 1.1f, 28, Texture, 1, Main); d.spike(u - l * .36f, -1, l * .34f, l * .7f, 28, Shade, 1); break;
        default: break;
    }
}

} // namespace

void drawCraftBox(Pen& pen, Craft craft, CraftBox const& b, int thrift) {
    auto rng = Rng{uint64_t(int64_t(b.x) * 7919 + int64_t(b.y) * 104729 + int(craft))};
    if (craft == Craft::City) return house(pen, b, rng);
    if (craft == Craft::Diorama) return niches(pen, b);
    if (craft == Craft::Flat) { if (std::min(b.w, b.h) > 50) emblem({pen, b.x, b.y}, craft, std::min({b.w, b.h, 110.f}) - 34, true, rng); return; }     // calm areas, no pattern
    bool tall = b.h > b.w * 1.3f;
    float m = std::min(b.w, b.h), l = std::max(b.w, b.h), in = 3.6f;
    // What the outline and the material on top leave free.
    float x0 = -b.w / 2 + (b.open & 8 ? in : 0), x1 = b.w / 2 - (b.open & 2 ? in : 0), y0 = -b.h / 2 + (b.open & 4 ? in : 0), y1 = b.h / 2 - (b.open & 1 ? std::max(in, b.lid) : 0);
    Hand d {pen, b.x + (x0 + x1) / 2, b.y + (y0 + y1) / 2}; float w = x1 - x0, h = y1 - y0;
    if (m < 46) {
        // Beams: the ends and every third part carry a design, what lies between is quieter.
        int n = std::max(1, int(l / 30 + .5f)), seed = int(std::floor(b.x / 30)) * 7 + int(std::floor(b.y / 30)) * 5; float o = (tall ? h : w) / n;
        for (int i = 0; i < n; i++) {
            float t = (i + .5f - n / 2.f) * o; Hand f = d; if (tall) f.y += t; else f.x += t;
            int edge = std::min(i, n - 1 - i); auto same = Rng{rng.s + unsigned(edge) * 131};       // the same from both ends
            int kind = n == 1 ? std::abs(seed) : edge % 3 == 0 ? std::abs(seed) + edge : edge % 3 == 1 ? 4 : 2;
            f.flip = i > n / 2;
            if (thrift > 3) {
                // Very long levels: a full design now and then, a cut stone in the others.
                if (edge % 3) continue;
                if ((seed + edge) % 3) { float g = std::min(tall ? w : h, o); f.gem(0, 0, g * .5f, g * .5f, Texture, 6); f.gem(0, 0, g * .26f, g * .26f, Edge, 7); continue; }
            }
            if (thrift > 2 && edge % 2) { f.gem(0, 0, 8, 8, Texture, 6); continue; }
            mini(f, craft, (tall ? w : o) - 2.4f, (tall ? o : h) - 2.4f, thrift && kind != 4 ? 0 : kind, thrift > 1, same);
            if (n > 1 && i) { if (tall) d.rect(0, t - o / 2, w * .8f, 1.2f, Texture, 6); else d.rect(t - o / 2, 0, 1.2f, h * .8f, Texture, 6); }
        }
        return;
    }
    float rim = grown(craft) ? 13.f : 9.f;
    if (!thrift && m >= 60 && rng.next() < .62f) { bool main = false; fields(d, craft, x0 - (x0 + x1) / 2 + (b.open & 8 ? rim : 4), y0 - (y0 + y1) / 2 + (b.open & 4 ? rim : 4), x1 - (x0 + x1) / 2 - (b.open & 2 ? rim : 4), y1 - (y0 + y1) / 2 - (b.open & 1 ? rim : 4), l > 200 ? 4 : l > 110 ? 3 : 2, main, rng); return; }
    // One large drawing, smaller ones on both sides, mirrored.
    float s = std::min({m * .78f, 100.f, h * .84f});
    emblem(d, craft, s, !thrift && s > 40, rng);
    float room = ((tall ? h : w) - s) / 2 - 8; h = std::min((tall ? w : h) - 2 * rim, 84.f);
    if (room < 16 || h < 14) return;
    float wide = std::clamp(h * 1.1f, 20.f, 74.f);
    int n = std::max(1, std::min(4, int(room / (wide + 6)))); wide = std::min(wide, room / n - 6);
    if (wide < 12) return;
    for (int i = 0; i < n; i++) for (int e : {-1, 1}) {
        float o = e * (s / 2 + 6 + (i + .5f) * (room / n));
        auto same = Rng{rng.s + unsigned(i) * 77};
        Hand f {pen, tall ? d.x : d.x + o, tall ? d.y + o : d.y, 1, 5, 0, e < 0};
        if (i % 2) emblem(f, craft, std::min(wide, h) * .7f, false, same); else if (tall) filler(f, craft, h, wide, same); else filler(f, craft, wide, h, same);
    }
}

// The rim of a block: what it is made of, and what grows on it. inside: whether a place belongs to the shape.
void drawCraftEdge(Pen& pen, Craft craft, Surface const& s, bool covered, int thrift) {
    if (craft == Craft::Flat || craft == Craft::Diorama || craft == Craft::None) return;
    auto rng = Rng{uint64_t(int(s.x) * 7717 + int(s.y) * 1031 + int(s.ux * 9) * 77 + int(craft))};
    float a = std::atan2(-s.uy, s.ux), up = s.ux, half = s.len / 2;
    Hand d {pen, s.x, s.y, 1, 3, a};
    bool top = up > .3f, below = up < -.3f;
    if (thrift > 3) return;
    if (thrift > 2 || (thrift > 1 && !below)) covered = top = true;
    if (!top || !covered) for (float u = -half + rng.range(5, 16); u < half - 5; u += (top ? rng.range(34, 80) : below ? rng.range(17, 44) : rng.range(40, 96)) * (thrift ? 2.5f : 1)) {
        float l = top ? rng.range(4, 7) : below ? rng.range(6, 14) * (rng.next() < .2f ? 1.4f : 1) : rng.range(4, 8);
        P t = d.at(u, l + 3); if (pen.solid(t.x, t.y)) continue;
        d.flip = false; growth(d, craft, u, l, rng, below);
    }
    // Stones or plates along the inside.
    if (s.thick < 44 || (top && covered)) return;
    d.z = 5; float deep = std::min(s.thick * .2f, 15.f);
    if (thrift) return;
    if (grown(craft)) { for (float u = -half + 4; u < half - 9;) { float w = std::min(rng.range(13, 34), half - 4 - u), h = deep * rng.range(.6f, 1.1f); if (w > 6 && rng.next() < .86f) stone(d, u + .7f, -3.2f, w - 1.4f, h, rng, 4, up * .6f + rng.next() > .8f); u += w; } }
    else {
        d.rect(0, -8.4f, s.len - 17, 1.1f, Texture, 5);
        for (float u = -half + rng.range(14, 30); u < half - 20;) { float w = std::min(rng.range(16, 46), half - 12 - u); if (w < 10) break; d.rect(u + w / 2, -6, w, 5.4f, Texture, 5); d.rect(u + w / 2, -5.4f, w - 1.6f, 3.4f, up > .3f ? Main : Detail, 6); if (w > 22) for (int e : {-1, 1}) d.disc(u + w / 2 + e * (w / 2 - 4), -6, 2, 2, Edge, 7); u += w + rng.range(18, 60); }
    }
}

// A slope that stands alone. c is its right angle.
void drawCraftWedge(Pen& pen, Craft craft, Pen::P a, Pen::P b, Pen::P c) {
    if (craft == Craft::Flat || craft == Craft::Diorama || craft == Craft::None) return;
    auto rng = Rng{uint64_t(int(c.x) * 919 + int(c.y) * 7 + int(craft))};
    float ab = std::hypot(b.x - a.x, b.y - a.y), bc = std::hypot(c.x - b.x, c.y - b.y), ca = std::hypot(a.x - c.x, a.y - c.y), sum = ab + bc + ca, r = bc * ca / sum;
    if (r < 5) return;
    P m {(a.x * bc + b.x * ca + c.x * ab) / sum, (a.y * bc + b.y * ca + c.y * ab) / sum};
    Hand d {pen, 0, 0};
    auto in = [&](P p, float inset) { float k = 1 - inset / r; return P{m.x + (p.x - m.x) * k, m.y + (p.y - m.y) * k}; };
    auto face = [&](float inset, int slot, int zo) { if (inset < r) d.tri(in(a, inset), in(b, inset), in(c, inset), slot, zo); };
    // Three sides that lean towards the middle, each in another light.
    float o = 3.4f, i = std::min(r * .52f, 11.f);
    auto side = [&](P p, P q, int slot) { d.quad(in(p, o), in(q, o), in(q, i), in(p, i), slot, 6); };
    P top = b.y > a.y ? b : a, low = b.y > a.y ? a : b; (void)top; (void)low;
    side(a, b, a.y + b.y > 2 * c.y ? Main : Detail); side(b, c, Texture); side(c, a, a.y + b.y > 2 * c.y ? Detail : Texture);
    face(i, Fill, 7);
    Hand e {pen, m.x, m.y}; float s = (r - i) * 1.9f;
    if (s > 9) emblem(e, craft, std::min(s * 1.05f, 60.f), false, rng); else { e.gem(0, 0, 6, 6, Edge, 8); e.gem(0, 0, 3, 3, Accent, 9); }
}

// Small ones stand around every spike.
void drawCraftSpikes(Pen& pen, Craft craft, std::vector<SpikeSpot> const& row, int thrift) {
    if (craft == Craft::Flat) return;
    auto rng = Rng{uint64_t(int(row[0].x) * 31 + int(row[0].y) * 17 + int(craft))};
    int n = int(row.size());
    for (int i = 0; i < n; i++) {
        auto& s = row[i];
        if (s.h < 14) continue;
        Hand d {pen, s.x, s.y, 1, 3, s.rot * DEG};
        float f = -s.h / 2, w = s.w;
        pen.put(1886, s.x, s.y, 0, w / 22, w / 22, Glow, Glow, 1, 0);
        for (int e : {-1, 1}) for (int j = 0; j < (thrift ? 1 : 2); j++) {
            float u = e * w * (j ? .28f : .46f), h = s.h * (j ? .72f : .48f) * rng.range(.85f, 1.1f), r = e * (j ? 9.f : 21.f), g = w * (j ? .24f : .2f);
            int slot = j ? Shade : Texture;
            switch (craft) {
                case Craft::Cave: case Craft::Ice: case Craft::Gem: d.crystal(u, f, g * 1.1f, h, r, slot, j ? Texture : Edge, 2 - j); break;
                case Craft::Abyss: case Craft::Tide: d.ribbon(4, Hand::curve({u, f}, {u + e * w * .1f, f + h * .6f}, {u - e * w * .06f, f + h}), g, .5f, slot, 2 - j); if (!j) d.disc(u - e * w * .06f, f + h, 2.4f, 2.4f, Edge, 3); break;
                case Craft::Dragon: case Craft::Eclipse: case Craft::Jungle: d.ribbon(4, Hand::curve({u, f}, {u + e * w * .2f, f + h * .5f}, {u + e * w * .02f, f + h}), g, .4f, slot, 2 - j); if (!j) d.ribbon(3, Hand::curve({u, f}, {u + e * w * .2f, f + h * .5f}, {u + e * w * .02f, f + h}), g * .3f, .3f, Edge, 3); break;
                case Craft::Relic: case Craft::City: case Craft::Circuit: d.rect(u, f + h * .4f, g * .7f, h * .8f, slot, 2 - j); d.spike(u, f + h * .8f, g * .7f, h * .3f, 0, Edge, 2 - j); break;
                default: d.spike(u, f, g * 1.2f, h, r, slot, 2 - j, j ? -1 : Edge); break;
            }
        }
    }
}

// ---- the picture behind the level ----
void drawCraftScene(Pen& pen, Craft craft, int thrift) {
    auto rng = pen.rng;
    float len = pen.length;
    auto floor = [&](float x) { return pen.floor(x); };
    float wide = thrift > 1 ? 2.1f : 1;       // the last way to save: the same pictures, further apart
    // A fan of light that comes from one point.
    auto shine = [&](float x, float y, float from, float to, int n, float l, float w) {
        for (int i = 0; i < n; i++) { float r = from + (to - from) * (i + rng.range(.1f, .9f)) / n, k = l * rng.range(.7f, 1.1f); pen.put(1011, x + std::sin(r * DEG) * k / 2, y + std::cos(r * DEG) * k / 2, r, w * rng.range(.4f, 1.3f), k / 30, Light, Light, -5, 2); }
    };
    auto back = [&](float x, float y, float k, bool flip = false) { return Hand{pen, x, y, k, -5, 0, flip}; };
    auto close = [&](float x, float y, float k, bool flip = false) { return Hand{pen, x, y, k, -3, 0, flip}; };
    int step = 0;
    switch (craft) {
        case Craft::Tide: {
            // Waves as high as houses, one behind the other, foam on their crests and a low moon.
            for (float x = 120; x < len; x += 760 * wide) { float y = floor(x) + 215; auto d = back(x, y, 1); d.light(0, 0, 380, Light, 2); d.disc(0, 0, 74, 74, Light, 3); d.disc(0, 0, 58, 58, Edge, 3); }
            for (int layer = 0; layer < 2; layer++) for (float x = layer ? -60.f : 40.f; x < len; x += (layer ? rng.range(230, 330) : rng.range(170, 250)) * wide) {
                float k = layer ? rng.range(.8f, 1.05f) : rng.range(1.15f, 1.5f), b = floor(x); bool flip = false;
                auto d = layer ? close(x, b, k, flip) : back(x, b, k, flip);
                int body = layer ? Near : Far, line = layer ? Main : Shade, zo = layer ? 3 : 5;
                // The back rises, turns over and rolls in.
                auto way = [](float t) { return t < .45f ? P{150 - 150 * (t / .45f), 150 * std::sin(t / .45f * PI / 2) * .82f} : Hand::spiral(0, 78, 45, 20, 0, -250)((t - .45f) / .55f); };
                d.ribbon(18, way, 110, 5, body, zo, .55f); d.tri({40, 0}, {190, 0}, {60, 120}, body, zo); d.rect(70, 14, 190, 34, body, zo);
                if (layer) d.ribbon(18, [&](float t) { P p = way(t), q = way(std::min(1.f, t + .02f)), o = way(std::max(0.f, t - .02f)); float l = std::hypot(q.x - o.x, q.y - o.y), w = (110 + (5 - 110) * std::pow(t, .55f)) / 2; return P{p.x + (q.y - o.y) / l * w, p.y - (q.x - o.x) / l * w}; }, 1.5f, 3.4f, layer ? Edge : line, zo + 1);
                if (!thrift && layer) for (int i = 1; i < 3; i++) d.ribbon(16, [&](float t) { t = t * .8f; P p = way(t), q = way(t + .02f), o = way(std::max(0.f, t - .02f)); float l = std::hypot(q.x - o.x, q.y - o.y), w = (110 + (5 - 110) * std::pow(t, .55f)) / 2 * (1 - i * .36f); return P{p.x + (q.y - o.y) / l * w, p.y - (q.x - o.x) / l * w}; }, 7.f - i * 2, 1.2f, Far, zo + 1);
                for (int i = 0; i < (thrift ? 5 : 11); i++) { float w = (-10 - i * 21.f) * DEG, r = 45 + rng.range(-2, 9); float s = rng.range(5, 13); d.disc(std::sin(w) * r, 78 + std::cos(w) * r, s, s, layer ? Edge : Texture, zo + 2); }
                for (int i = 0; i < 6; i++) { float s = rng.range(1.5f, 4); d.disc(rng.range(-95, -30), rng.range(70, 165), s, s, layer ? Edge : Texture, zo + 2); }
            }
            break; }
        case Craft::Abyss: {
            // The bones of something huge, light from far above, and jellyfish.
            for (float x = 160; x < len; x += 560 * wide) shine(x, floor(x) + 400, 150, 212, 7, 420, 1.1f);
            for (float x = 20; x < len; x += 640 * wide) {
                float b = floor(x) - 6; auto d = back(x, b, 1.1f);
                d.ribbon(8, Hand::curve({-20, 210}, {200, 285}, {430, 170}), 20, 8, Far, 5);
                for (int i = 0; i < 7; i++) { float u = 20 + i * 54.f, v = 246 - std::abs(i - 2.4f) * 13, w = 40 - i * 3.f; d.ribbon(8, Hand::curve({u, v}, {u - w * 2.2f, v * .62f}, {u - w * .1f, 6.f + i * 3}), 15 - i, 3, i % 2 ? Far : Near, 4 + i % 2); d.disc(u, v + 4, 24 - i, 17, Far, 6); }
            }
            for (float x = 260; x < len; x += rng.range(280, 430) * wide) {
                float y = floor(x) + rng.range(130, 230), k = rng.range(.6f, 1.15f); auto d = close(x, y, k);
                d.light(0, 6, 150, Glow, 2);
                for (int i = 0; i < 5; i++) { float u = (i - 2) * 9.f, p = rng.range(0, 6); d.ribbon(6, [=](float t) { return P{u + std::sin(t * 6 + p) * 6 * t, -t * (48 + 9 * (i % 2 ? 1 : 2))}; }, 3.2f, .5f, i % 2 ? Main : Texture, 3); }
                d.disc(0, 6, 58, 42, Main, 4); d.disc(0, 9, 48, 32, Texture, 5); d.disc(-9, 14, 15, 9, Edge, 6, -20);
                for (int i = -2; i <= 2; i++) d.disc(i * 12.f, -4, 13, 10, Main, 5);
            }
            break; }
        case Craft::Cave: {
            // Crystals taller than the screen. They glow where they grow out of the rock.
            for (float x = 60; x < len; x += rng.range(250, 340) * wide) {
                bool up = step++ % 3 != 1; float b = up ? floor(x) - 14 : pen.ceiling(x) + 40; int n = thrift ? 5 : 8;
                Hand d {pen, x, b, 1, -5, up ? 0 : PI};
                d.light(0, 10, 330, Light, 3); d.light(0, 0, 190, Glow, 3);
                for (int i = 0; i < n; i++) { float r = (i - (n - 1) / 2.f) * (112.f / n) + rng.range(-5, 5), l = (235 - std::abs(r) * 1.5f) * rng.range(.75f, 1.08f); d.crystal(std::sin(r * DEG) * 26, 0, rng.range(26, 46), l, r, i % 2 ? Far : Near, i % 3 == 0 ? Main : Shade, 4 + i % 3); }
                d.z = -3; for (int i = 0; i < 4; i++) { float r = (i - 1.5f) * 34 + rng.range(-8, 8), l = rng.range(50, 90); d.crystal(std::sin(r * DEG) * 20, 0, rng.range(13, 20), l, r, Detail, Main, 3); }
            }
            break; }
        case Craft::Dragon: {
            // One long body winds through the whole level, its spine full of plates.
            for (float x = 200; x < len; x += 640 * wide) shine(x, floor(x) + 370, 140, 220, 6, 380, 1);
            auto way = [&](float x) { return P{x, floor(x) + 150 + std::sin(x * .0125f) * 86 + std::sin(x * .031f) * 14}; };
            float s = thrift ? 60.f : 30.f;
            for (float x = -60; x < len; x += s) {
                P a = way(x), b = way(x + s); float l = std::hypot(b.x - a.x, b.y - a.y), nx = -(b.y - a.y) / l, ny = (b.x - a.x) / l, w = 62, r = std::atan2(nx, ny) / DEG;
                Hand d {pen, 0, 0, 1, -5}; auto off = [&](P p, float o) { return P{p.x + nx * o, p.y + ny * o}; };
                P m {(a.x + b.x) / 2, (a.y + b.y) / 2}, top = off(m, w / 2 - 3);
                d.quad(off(a, -w / 2), off(a, w / 2), off(b, w / 2), off(b, -w / 2), Far, 4); d.disc(a.x, a.y, w, w, Far, 4);
                d.spike(top.x, top.y, s * .85f, s * (step % 2 ? .95f : .7f), r - 16, Near, 3, Shade);
                for (int j = 0; j < 3; j++) { P c = off(m, 14 - j * 15.f); d.disc(c.x + (j % 2 ? s * .25f : -s * .25f), c.y, s * .8f, 17, Near, 5, r); d.disc(c.x + (j % 2 ? s * .25f : -s * .25f), c.y + 2.5f, s * .8f - 3, 14, Far, 6, r); }
                P u = off(m, -w / 2 + 4); d.rect(u.x, u.y, s * .82f, 7, Shade, 6, r); step++;
            }
            break; }
        case Craft::Jungle: {
            // Trunks like towers, lianas between them, light that falls through the leaves.
            for (float x = 200; x < len; x += 480 * wide) shine(x - 60, floor(x) + 390, 142, 176, 5, 430, 1.4f);
            for (int layer = 0; layer < 2; layer++) for (float x = layer ? 130.f : 20.f; x < len; x += (layer ? rng.range(330, 470) : rng.range(130, 200)) * wide) {
                float b = floor(x), t = pen.ceiling(x) + 90 - b, w = layer ? rng.range(38, 56) : rng.range(20, 34), lean = rng.range(-22, 22); int c = layer ? Near : Far, zo = layer ? 4 : 3;
                auto d = layer ? close(x, b, 1) : back(x, b, 1);
                d.ribbon(6, Hand::curve({0, -4}, {lean, t * .5f}, {lean * .4f, t}), w * 1.25f, w * .8f, c, zo);
                for (int e : {-1, 1}) { d.ribbon(4, Hand::curve({e * w * .2f, w * 1.5f}, {e * w * .5f, w * .3f}, {e * w * 1.5f, -3}), w * .5f, 3, c, zo); d.ribbon(4, Hand::curve({lean * .5f, t * .62f}, {e * w * .9f, t * .74f}, {e * w * 2.3f, t * .8f}), w * .36f, 3, c, zo); }
                if (layer) { d.ribbon(5, Hand::curve({-w * .26f, 0}, {lean - w * .2f, t * .5f}, {lean * .4f - w * .14f, t}), 2.4f, 1, Shade, zo + 1); for (int i = 0; i < 4; i++) d.disc(lean * .5f + rng.range(-.3f, .3f) * w, t * rng.range(.1f, .6f), w * .2f, w * .34f, Shade, zo + 1); }
                // Crown and lianas.
                for (int i = 0; i < 5; i++) d.disc(lean * .4f + (i - 2) * w * .9f, t * (.86f + .05f * (i % 2)), w * 1.9f, w * 1.2f, c, zo);
                float n = (layer ? 400.f : 160.f) * wide, sag = rng.range(60, 120); d.ribbon(8, Hand::curve({0, t * .84f}, {n * .5f, t * .84f - sag * 1.6f}, {n, t * .84f}), 2.6f, 2.6f, c, zo);
                for (int i = 1; i < 6; i++) { P p = Hand::curve({0, t * .84f}, {n * .5f, t * .84f - sag * 1.6f}, {n, t * .84f})(i / 6.f); d.disc(p.x, p.y - 6, 8, 15, c, zo, i * 23.f); }
            }
            break; }
        case Craft::Eclipse: {
            // The sun is gone, only its edge burns. Everything stands black against it.
            for (float x = 230; x < len; x += 720 * wide) {
                float y = floor(x) + 185; auto d = back(x, y, 1);
                d.light(0, 0, 560, Light, 2); d.light(0, 0, 330, Glow, 2);
                for (int i = 0; i < (thrift ? 16 : 32); i++) { float r = i * 360.f / (thrift ? 16 : 32) + rng.range(-3, 3), l = i % 4 ? rng.range(24, 60) : rng.range(90, 150); d.spike(std::sin(r * DEG) * 66, std::cos(r * DEG) * 66, i % 4 ? 5 : 9, l, r, i % 4 ? Shade : Texture, 3); }
                d.disc(0, 0, 150, 150, Glow, 4); d.disc(0, 0, 144, 144, Edge, 4); d.disc(2, 1, 137, 137, Frame, 5); d.disc(-6, -4, 126, 126, Near, 6);
            }
            for (float x = -30; x < len; x += rng.range(240, 360) * wide) {
                // Rock arches with thorns on their backs.
                float w = rng.range(120, 210), h = rng.range(90, 175); auto d = close(x, floor(x) - 8, 1); auto way = Hand::curve({0, 0}, {w * .5f, h * 2}, {w, 0});
                d.ribbon(12, way, 34, 26, Near, 3); d.ribbon(12, [&](float t) { P p = way(t); return P{p.x, p.y + 13}; }, 1, 1.6f, Shade, 4);
                for (int i = 1; i < 10; i++) { P p = way(i / 10.f); d.spike(p.x, p.y + 6, 13, rng.range(18, 40), (i - 5) * 13.f, Near, 3); }
            }
            break; }
        case Craft::Lava: {
            // Volcanoes with open sides, ash over them, falls of lava between.
            for (float x = 160; x < len; x += rng.range(430, 540) * wide) {
                float b = floor(x) - 6, h = rng.range(190, 235), w = rng.range(330, 400); auto d = back(x, b, 1);
                d.light(0, h, 420, Light, 2); d.light(0, h + 4, 170, Glow, 2);
                for (int i = 0; i < 9; i++) { float r = rng.range(34, 82); d.disc(rng.range(-20, 20) + i * 9.f, h + 30 + i * 13.f, r + i * 5, r + i * 3, i % 2 ? Near : Far, 3); }
                d.quad({-w / 2, 0}, {-26, h}, {0, h}, {0, 0}, Near, 4); d.quad({0, 0}, {0, h}, {26, h}, {w / 2, 0}, Fill, 4); d.disc(0, h, 52, 11, Edge, 5);
                for (int i = 0; i < 3; i++) { float u = (i - 1) * 15.f, e = (i - 1) * 74.f + rng.range(-14, 14), m = rng.range(-22, 22); auto way = Hand::curve({u, h}, {u + m, h * .55f}, {e, h * (i == 1 ? .1f : .3f)}); d.ribbon(6, way, 11, 3, Main, 5); d.ribbon(6, way, 4.5f, 1, Edge, 6); }
                for (int i = 0; i < 7; i++) { float r = rng.range(-50, 50), l = rng.range(18, 74); d.gem(std::sin(r * DEG) * l, h + std::cos(r * DEG) * l, 4, 7, i % 2 ? Edge : Main, 6, r); }
            }
            for (float x = 390; x < len; x += rng.range(410, 560) * wide) {
                float b = floor(x), t = pen.ceiling(x) + 60 - b, w = rng.range(16, 30); auto d = close(x, b, 1);
                d.light(0, 10, 170, Glow, 1); d.rect(0, t / 2, w, t, Main, 2); d.rect(-w * .22f, t / 2, w * .2f, t, Edge, 3); d.rect(w * .3f, t / 2, w * .1f, t, Edge, 3);
                for (int i = 0; i < 5; i++) d.disc((i - 2) * w * .4f, 4, w * .6f, rng.range(10, 20), Edge, 3);
                for (int e : {-1, 1}) { d.rect(e * (w * .5f + 12), t / 2, 26, t, Near, 4); for (int i = 0; i < 3; i++) { float o = e * (w * .5f + 16 + i * 15.f); d.spike(o, -4, 30, rng.range(50, 120) - i * 14, e * 5.f, Near, 4); d.spike(o, t, 30, rng.range(50, 110) - i * 14, 180 - e * 5.f, Near, 4); } d.rect(e * (w * .5f + 1), t / 2, 1.6f, t, Shade, 5); }
            }
            break; }
        case Craft::Ice: {
            // Cliffs of ice around a gate, the low sun right behind it.
            for (float x = 210; x < len; x += 660 * wide) {
                float b = floor(x); auto d = back(x, b, 1);
                d.light(0, 86, 430, Light, 2); shine(x, b + 86, -80, 80, 11, 300, 1.1f); d.disc(0, 86, 86, 86, Edge, 3);
                for (int e : {-1, 1}) { d.flip = e < 0;
                    d.quad({62, 0}, {78, 150}, {130, 176}, {140, 0}, Far, 5); d.quad({140, 0}, {130, 176}, {196, 128}, {236, 0}, Near, 5); d.tri({78, 150}, {130, 176}, {104, 214}, Texture, 6); d.tri({130, 176}, {196, 128}, {104, 214}, Far, 6); d.quad({78, 150}, {96, 60}, {112, 60}, {130, 176}, Texture, 6);
                    d.ribbon(6, Hand::curve({104, 196}, {60, 240}, {0, 226}), 34, 26, Far, 5); d.ribbon(6, Hand::curve({104, 210}, {60, 256}, {0, 240}), 7, 6, Texture, 7);
                    for (int i = 0; i < 6; i++) d.spike(8 + i * 14.f, 216 - i * 1.5f, 9, rng.range(18, 52), 180, i % 2 ? Texture : Far, 6, Edge); }
                d.flip = false;
            }
            for (float x = 520; x < len; x += rng.range(300, 420) * wide) { auto d = close(x, floor(x) - 6, rng.range(.8f, 1.2f)); for (int i = 0; i < 6; i++) { float r = (i - 2.5f) * 15 + rng.range(-4, 4); d.crystal((i - 2.5f) * 14, 0, rng.range(20, 32), rng.range(70, 140) - std::abs(r), r, Near, i % 2 ? Far : Texture, 3); } }
            break; }
        case Craft::Storm: {
            // A black lid of clouds, a twister below it, lightning that branches.
            for (float x = 0; x < len; x += 62) { float t = pen.ceiling(x) + 34; auto d = back(x, t, 1); for (int i = 0; i < 3; i++) { float s = rng.range(90, 150); d.disc(rng.range(-20, 20), 30 - i * 26.f, s, s * .62f, i == 2 ? Far : Near, 7 - i); } }
            for (float x = 330; x < len; x += rng.range(620, 780) * wide) {
                float b = floor(x), h = pen.ceiling(x) + 10 - b; auto d = close(x, b, 1);
                for (int i = 0; i < 17; i++) { float t = i / 16.f, w = 24 + 190 * std::pow(t, 1.7f), u = std::sin(t * 4.4f) * 26; d.disc(u, t * h, w, 27 + 20 * t, i % 2 ? Near : Far, 2 + i % 2, -5); if (i % 3 == 0) d.ribbon(6, [=](float q) { return P{u + (q - .5f) * w * .86f, t * h - std::sin(q * PI) * (4 + 6 * t)}; }, .6f, 2, Shade, 5); }
                for (int i = 0; i < 12; i++) d.rect(rng.range(-80, 80), rng.range(4, 60), rng.range(3, 9), rng.range(3, 6), Main, 4, rng.range(0, 90));
            }
            for (float x = 90; x < len; x += rng.range(320, 460) * wide) {
                float t = pen.ceiling(x), h = t - floor(x); auto d = back(x, t, 1); P p {0, 10}; d.light(0, 0, 320, Light, 8);
                for (int i = 0; i < 8; i++) { P q {p.x + (i % 2 ? 26 : -20) * rng.range(.6f, 1.3f), p.y - h * .115f}; float w = 6 - i * .6f; d.bar(p.x, p.y, q.x, q.y, w + 4, Glow, 8); d.bar(p.x, p.y, q.x, q.y, w, Accent, 9); if (i % 3 == 1) { P m = q; for (int j = 0; j < 3; j++) { P n {m.x + (i % 2 ? 24.f : -24.f) * (j % 2 ? .4f : 1), m.y - 20}; d.bar(m.x, m.y, n.x, n.y, 2.4f - j * .6f, Accent, 9); m = n; } } p = q; }
            }
            break; }
        case Craft::Relic: {
            // A stone head looks out of the wall, a wheel of the sun behind it.
            for (float x = 220; x < len; x += 700 * wide) {
                float b = floor(x); auto d = back(x, b + 165, 1);
                d.light(0, 0, 470, Light, 2); for (int i = 0; i < 24; i++) { float r = i * 15.f; d.rect(std::sin(r * DEG) * 142, std::cos(r * DEG) * 142, i % 3 ? 9 : 16, i % 3 ? 20 : 34, Far, 3, r); }
                d.ring(0, 0, 262, 15, Far, 3, 28); d.ring(0, 0, 196, 4, Far, 3, 24);
                d.quad({-72, 78}, {72, 78}, {58, -92}, {-58, -92}, Near, 5); d.rect(0, 88, 168, 24, Near, 5); d.rect(0, 104, 132, 12, Far, 5); for (int i = -4; i <= 4; i++) d.rect(i * 18.f, 88, 9, 12, Far, 6);
                for (int e : {-1, 1}) { d.rect(e * 84.f, 6, 22, 84, Near, 5); d.rect(e * 84.f, -40, 14, 14, Far, 6); d.quad({e * 12.f, 34}, {e * 56.f, 44}, {e * 52.f, 18}, {e * 14.f, 14}, Frame, 6); d.light(e * 34.f, 27, 90, Glow, 7); d.disc(e * 34.f, 28, 16, 12, Edge, 7); d.rect(e * 35.f, 55, 50, 9, Far, 6, e * -10.f); d.bar(e * 44.f, 4, e * 38.f, -34, 3, Far, 6); }
                d.quad({-9, 48}, {9, 48}, {17, -8}, {-17, -8}, Far, 6); d.rect(0, -45, 74, 26, Frame, 6); for (int i = -3; i <= 3; i++) d.rect(i * 10.f, i % 2 ? -39 : -51, 8.6f, 12, Far, 7); d.rect(0, -80, 40, 5, Far, 6);
            }
            for (float x = 480; x < len; x += rng.range(240, 460) * wide) { if (std::abs(std::remainder(x - 220, 700.f)) < 175) continue; float h = rng.range(80, 210); auto d = close(x, floor(x), 1); d.rect(0, h / 2, 34, h, Near, 3); for (int i = -1; i <= 1; i++) d.rect(i * 10.f, h / 2, 2.4f, h, Shade, 4); d.rect(0, 6, 50, 13, Near, 4); d.rect(0, h - 5, 50, 11, Near, 4); d.quad({-25, h}, {-18, h + 20}, {2, h + 7}, {25, h}, Near, 4); for (int i = 0; i < 3; i++) d.rect(rng.range(-26, 26), h + rng.range(26, 54), rng.range(5, 11), rng.range(5, 9), Near, 4, rng.range(0, 90)); }
            break; }
        case Craft::Space: {
            // A black hole that swallows the light around it.
            for (float x = 250; x < len; x += 780 * wide) {
                Hand d {pen, x, floor(x) + 178, 1, -5, -16 * DEG};
                auto oval = [](float a, float b, float from = 0, float to = 1) { return [=](float t) { float w = (from + (to - from) * t) * 2 * PI; return P{std::cos(w) * a, std::sin(w) * b}; }; };
                d.light(0, 0, 520, Light, 2);
                for (int i = 0; i < 5; i++) d.ribbon(22, oval(196 - i * 22.f, 40 - i * 5.f, 0, .5f), 8 - i, 8 - i, i == 2 ? Glow : i % 2 ? Shade : Texture, 3);
                d.light(0, 0, 250, Glow, 4); d.disc(0, 0, 128, 128, Shade, 4); d.disc(0, 0, 118, 118, Edge, 5); d.disc(0, 0, 111, 111, Frame, 6);
                for (int i = 0; i < 5; i++) d.ribbon(22, oval(196 - i * 22.f, 40 - i * 5.f, .5f, 1), 8 - i, 8 - i, i == 2 ? Edge : i % 2 ? Shade : Texture, 7);
            }
            for (float x = 40; x < len; x += rng.range(130, 230) * wide) { auto d = close(x, floor(x) + rng.range(50, 290), rng.range(.35f, 1.1f)); float r = rng.range(0, 60); for (int i = 0; i < 6; i++) { float a = (r + i * 60) * DEG, b = (r + i * 60 + 60) * DEG, s = 26 + 6 * (i % 3), q = 26 + 6 * ((i + 1) % 6 % 3); d.tri({0, 0}, {std::sin(a) * s, std::cos(a) * s}, {std::sin(b) * q, std::cos(b) * q}, i < 2 || i == 5 ? Far : Near, 3); } d.disc(8, -5, 11, 9, Far, 4); d.disc(-9, 7, 7, 6, Near, 4); }
            break; }
        case Craft::City: {
            // A street at night: roofs, water towers, wires, one huge moon.
            for (float x = 260; x < len; x += 740 * wide) { auto d = back(x, floor(x) + 205, 1); d.light(0, 0, 460, Light, 2); d.disc(0, 0, 134, 134, Light, 3); d.disc(0, 0, 122, 122, Haze, 3); d.disc(-24, 20, 30, 28, Light, 4); d.disc(22, -18, 20, 18, Light, 4); }
            for (int layer = 0; layer < 2; layer++) for (float x = 0; x < len;) {
                float f = floor(x), w = 24 * std::round(rng.range(3, 6)), h = 30 * std::round(layer ? rng.range(2, 5) : rng.range(5, 9)); int c = layer ? Near : Far; auto d = layer ? close(x + w / 2, f, 1) : back(x + w / 2, f, 1); int zo = layer ? 3 : 5;
                d.rect(0, h / 2, w, h, c, zo); d.rect(0, h, w + 8, 5, c, zo); d.rect(-w / 2 + 1, h / 2, 1.6f, h, Shade, zo + 1);
                int nx = int(w / 24), ny = int(h / 30); for (int i = 0; i < nx; i++) for (int j = 0; j < ny; j++) { float r = rng.next(), u = -w / 2 + 12 + i * 24.f, v = 17 + j * 30.f; if (thrift && r > .3f) continue; int g = r < (layer ? .22f : .12f) ? Accent : r < .3f ? Edge : layer ? Far : Near; d.rect(u, v, 10, 15, g, zo + 1); d.rect(u, v, 1.3f, 15, c, zo + 2); d.rect(u, v + 2, 10, 1.3f, c, zo + 2); }
                switch (rng.pick(4)) {
                    case 0: d.rect(0, h + 28, 26, 22, c, zo); d.tri({-16, h + 39}, {16, h + 39}, {0, h + 53}, c, zo); for (int e : {-1, 1}) d.bar(e * 10.f, h, e * 8.f, h + 20, 2, c, zo); break;
                    case 1: d.rect(w * .2f, h + 26, 2, 52, c, zo); for (int i = 0; i < 3; i++) d.rect(w * .2f, h + 26 + i * 9.f, 18 - i * 4.f, 1.6f, c, zo); d.disc(w * .2f, h + 53, 4, 4, Accent, zo + 1); break;
                    case 2: d.tri({-w / 2 - 4, h}, {w / 2 + 4, h}, {0, h + w * .4f}, c, zo); d.disc(0, h + w * .13f, 13, 13, Edge, zo + 1); d.rect(0, h + w * .13f, 1.4f, 13, c, zo + 2); break;
                    default: d.rect(-w * .2f, h + 9, 20, 16, c, zo); d.rect(w * .2f, h + 6, 28, 9, c, zo); break;
                }
                if (layer && rng.next() < .5f) { d.light(w * .5f + 6, h * .6f, 80, Glow, 5); d.rect(w * .5f + 7, h * .6f, 13, 42, Edge, 5); d.rect(w * .5f + 7, h * .6f, 10.4f, 39.4f, Near, 6); for (int i = 0; i < 3; i++) d.rect(w * .5f + 7, h * .6f + 12 - i * 12.f, 5.5f, i % 2 ? 2 : 6, i % 2 ? Edge : Accent, 7); }
                x += w + (layer ? rng.range(40, 170) : rng.range(-4, 14));
            }
            break; }
        case Craft::Furnace: {
            // A dial as high as a house with the fire behind it, wheels and girders black in front.
            for (float x = 240; x < len; x += 720 * wide) {
                auto d = back(x, floor(x) + 172, 1);
                d.light(0, 0, 620, Light, 2); shine(x, floor(x) + 172, 0, 330, 12, 330, 1.2f);
                d.disc(0, 0, 268, 268, Near, 3); d.disc(0, 0, 250, 250, Shade, 4); d.disc(0, 0, 244, 244, Haze, 5); d.light(0, 0, 230, Glow, 6); d.ring(0, 0, 176, 3, Far, 6, 26);
                for (int i = 0; i < 60; i += thrift ? 5 : 1) { float r = i * 6.f; bool big = i % 5 == 0; float o = big ? 104 : 114; d.rect(std::sin(r * DEG) * o, std::cos(r * DEG) * o, big ? 8 : 2.4f, big ? 26 : 8, Near, 6, r); }
                d.wheel(-34, -44, 92, 12, Far, Haze, 6, 8); d.wheel(40, 30, 66, 10, Far, Haze, 6, 20);
                for (int i = 0; i < 2; i++) { float r = (step % 2 ? 40 : 0) + (i ? 66 : -40), l = i ? 104 : 74; P e {std::sin(r * DEG), std::cos(r * DEG)}; d.spike(-e.x * 22, -e.y * 22, i ? 11 : 15, l + 22, r, Near, 11); d.disc(e.x * l * .66f, e.y * l * .66f, 15, 15, Near, 11); d.disc(e.x * l * .66f, e.y * l * .66f, 8, 8, Haze, 12); }
                d.disc(0, 0, 24, 24, Near, 13); d.disc(0, 0, 10, 10, Edge, 14); step++;
            }
            for (float x = 560; x < len; x += 720 * wide) {
                float b = floor(x), t = pen.ceiling(x) + 30 - b; auto d = close(x, b, 1);
                for (int e : {-1, 1}) d.lattice(e * 74.f, 0, 36, t, 5, Near, 3);
                d.a = PI / 2; d.y += t * .56f; d.x -= 74; d.lattice(0, 0, 30, 148, 4.5f, Near, 3); d.a = 0; d.x += 74; d.y = b;
                d.wheel(4, t * .56f - 62, 96, 12, Near, Far, 4, 6); d.chain(-32, t * .56f, t, 9, Near, 3); d.chain(36, t * .56f, t, 9, Near, 3);
                d.light(4, t * .3f, 240, Glow, 1);
            }
            break; }
        case Craft::Circuit: {
            // Towers with glowing heads, light runs down their fronts into the ground.
            for (int layer = 0; layer < 2; layer++) for (float x = layer ? 150.f : 30.f; x < len; x += (layer ? rng.range(250, 350) : rng.range(90, 150)) * wide) {
                float b = floor(x), h = 18 * std::round(layer ? rng.range(6, 11) : rng.range(8, 14)), w = 18 * std::round(layer ? rng.range(3, 5) : rng.range(2, 4)); int c = layer ? Near : Far, zo = layer ? 3 : 4;
                auto d = layer ? close(x, b, 1) : back(x, b, 1);
                if (!layer) {
                    d.rect(0, h / 2, w, h, c, zo); d.rect(0, h + 5, w * .6f, 10, c, zo); d.rect(w * .2f, h + 26, 2, 34, c, zo); d.rect(-w / 2 + 1, h / 2, 1.4f, h, Shade, zo + 1);
                    for (int i = 0; i < (thrift ? 3 : 7); i++) d.rect(rng.range(-.28f, .28f) * w, 14 + i * h / 8, 9 * std::round(rng.range(1, 3)), 3, i % 3 ? Shade : Texture, zo + 1);
                    continue;
                }
                float W = w + 36, H = 54;
                d.light(0, h + H / 2, W * 2.4f, Light, 2);
                for (int i = 0; i < 2; i++) { float o = i ? 0 : 1.6f; int q = i ? c : Main; d.rect(0, h / 2, w + 2 * o, h, q, zo + i); d.rect(0, h + H / 2, W + 2 * o, H + 2 * o, q, zo + i); if (i) { d.rect(0, h + H / 2 + 3, W - 8, H - 14, Detail, zo + 1); for (int j = 0; j < 3; j++) d.rect(0, h + 16 + j * 13.f, W - 8, 1.2f, c, zo + 2); } for (int e = -1; e <= 1; e++) d.rect(e * (W - 14) / 2, h + H + 6, 14 + 2 * o, 12 + 2 * o, q, zo + i); }
                d.put(1011, 0, h * .36f, 0, (w - 8) / 30, h * .72f / 30, Glow, 5); d.put(1011, 0, h + 17, 0, (W - 6) / 30, 34 / 30.f, Glow, 5);
                for (int e = -1; e <= 1; e++) {
                    float u = e * W * .3f, v = h + 31, n = e * w * .24f, k = e ? h * rng.range(.35f, .62f) : h * .12f;
                    d.bar(u, v, u, h + 8, 2.6f, Accent, 6); d.bar(u, h + 8, n, h - 8, 2.6f, Accent, 6); d.bar(n, h - 7, n, k, 2.6f, Accent, 6);
                    for (float q : {v, k}) { d.rect(n + (q == v ? u - n : 0), q, 15, 15, Accent, 7); d.rect(n + (q == v ? u - n : 0), q, 11, 11, c, 8); d.rect(n + (q == v ? u - n : 0), q, 5, 5, Edge, 9); }
                }
            }
            for (float x = 80; x < len; x += rng.range(110, 210) * wide) { float b = floor(x), l = rng.range(120, 260), y = b + rng.range(150, 260), w = rng.range(2, 9); pen.put(1011, x, y, 0, w / 30, l / 30, Light, Light, -5, 2); pen.put(916, x, y - l / 2, 0, w / 15, .16f, Texture, Texture, -5, 3); }
            break; }
        case Craft::Gem: {
            // Cut stones bigger than the player's way is high, over peaks that are cut the same way.
            for (float x = 210; x < len; x += 560 * wide) {
                float y = floor(x) + 190; auto d = back(x, y, 1);
                shine(x - 90, floor(x) + 420, 140, 188, 7, 460, 1.5f); d.light(0, 0, 470, Light, 2); d.light(0, 0, 250, Glow, 3);
                d.a = (step++ % 2 ? 9 : -7) * DEG; d.brilliant(0, 0, 214, {Main, Shade, Texture, Far, Near}, 4);
                for (int i = 0; i < 7; i++) { float r = i * 51.f + rng.range(-12, 12), l = rng.range(125, 185), k = rng.range(16, 40); P e {std::sin(r * DEG) * l, std::cos(r * DEG) * l}; d.tri({e.x - k * .5f, e.y}, {e.x, e.y + k * .7f}, {e.x + k * .1f, e.y - k * .6f}, i % 2 ? Texture : Shade, 4); d.tri({e.x, e.y + k * .7f}, {e.x + k * .5f, e.y + k * .1f}, {e.x + k * .1f, e.y - k * .6f}, Far, 4); }
            }
            for (int layer = 0; layer < 2; layer++) for (float x = -40; x < len; x += (layer ? rng.range(105, 160) : rng.range(80, 120)) * wide) {
                float h = layer ? rng.range(44, 104) : rng.range(80, 150), w = h * rng.range(1.1f, 1.5f); auto d = layer ? close(x, floor(x) - 8, 1) : back(x, floor(x) - 8, 1); int a = layer ? Near : Far, zo = layer ? 3 : 6;
                P top {rng.range(-.12f, .12f) * w, h}, m {rng.range(-.05f, .12f) * w, h * .42f}, l {-w / 2, 0}, r {w / 2, 0}, o {rng.range(-.08f, .08f) * w, 0};
                d.tri(l, top, m, layer ? Detail : Texture, zo); d.tri(l, m, o, a, zo); d.tri(top, r, m, a, zo); d.tri(m, r, o, layer ? Frame : Near, zo);
            }
            break; }
        case Craft::Midnight: {
            // Rhombs stand like teeth in front of the moon, stars hang on chains between them.
            for (float x = 300; x < len; x += 760 * wide) { auto d = back(x, floor(x) + 195, 1); d.light(0, 0, 520, Light, 2); for (int i = 0; i < 4; i++) d.ring(0, 0, 178 + i * 44.f, 2.6f - i * .5f, Shade, 2, thrift ? 18 : 30); d.disc(0, 0, 150, 150, Main, 3); d.disc(26, 16, 128, 128, Far, 4); }
            for (float x = 60; x < len; x += rng.range(210, 270) * wide) {
                bool up = step++ % 2; float b = up ? floor(x) + 4 : pen.ceiling(x) + 30, w = rng.range(112, 144), h = w * 1.9f; auto d = close(x, b, 1); if (!up) d.a = PI;
                d.gem(0, 0, w + 20, h + 38, Shade, 2); d.gem(0, 0, w + 16, h + 30, Near, 3); d.gem(0, 0, w - 12, h - 23, Shade, 4); d.gem(0, 0, w - 15, h - 28, Far, 5); d.gem(0, 0, w * .56f, h * .56f, Near, 6);
                // What lies between the two frames: pieces that do not repeat.
                for (int e : {-1, 1}) for (int i = 0; i < 4; i++) { float q = (i + .7f) / 4.6f, u = e * (w * .39f) * (1 - q), v = h * .39f * q, k = rng.range(9, 17); int c = rng.pick(4); if (c == 0) d.tri({u - k / 2, v - k / 2}, {u + k / 2, v - k / 2}, {u, v + k / 2}, Texture, 6); else if (c == 1) { d.gem(u, v, k, k * 1.7f, Shade, 6); d.gem(u, v, k * .5f, k * .85f, Far, 7); } else if (c == 2) for (int j = 0; j < 3; j++) d.rect(u, v + j * 4.5f - 4.5f, k * 1.1f, 1.8f, Texture, 6, e * 28.f); else d.rect(u, v, k * .6f, k * .6f, Shade, 6, 45); }
                d.gem(0, h * .39f, 12, 40, Edge, 7); d.light(0, h * .39f, 90, Glow, 6);
            }
            for (float x = 170; x < len; x += rng.range(230, 330) * wide) {
                // Lanterns on chains.
                float t = pen.ceiling(x) + 20, l = rng.range(60, 130); auto d = close(x, t, 1); d.chain(0, -l, 0, 7, Shade, 8);
                d.light(0, -l - 30, 130, Glow, 7); for (int i = 0; i < 2; i++) { d.quad({-9.f + i * 1.5f, -l - 8.f - i}, {9.f - i * 1.5f, -l - 8.f - i}, {15.f - i * 1.5f, -l - 30}, {-15.f + i * 1.5f, -l - 30}, i ? Near : Shade, 8 + i); d.tri({-15.f + i * 1.5f, -l - 30}, {15.f - i * 1.5f, -l - 30}, {0, -l - 62.f + i * 3}, i ? Near : Shade, 8 + i); }
                d.gem(0, -l - 31, 9, 26, Main, 10); d.rect(0, -l - 7, 22, 3, Shade, 10);
            }
            break; }
        case Craft::Flat: {
            // Bands that rise and fall together, like a wave drawn with a ruler.
            for (float x = 260; x < len; x += 820 * wide) { auto d = back(x, floor(x) + 205, 1); for (int i = 0; i < 3; i++) d.disc(0, 0, 176 - i * 52.f, 176 - i * 52.f, i % 2 ? Haze : Light, 2 + i); }
            for (int layer = 0; layer < 2; layer++) {
                std::vector<P> v {{-90, layer ? 40.f : 130.f}}; bool up = true;
                while (v.back().x < len) {
                    float y = v.back().y, to = 10 * std::round(up ? rng.range(layer ? 90 : 190, layer ? 140 : 250) / 10 : rng.range(layer ? 10 : 70, layer ? 50 : 130) / 10);
                    v.push_back({v.back().x + std::abs(to - y), to}); up = !up;
                    if (rng.next() < .5f) v.push_back({v.back().x + 30 * std::round(rng.range(1, 3)), to});
                }
                Hand d {pen, 0, 0, 1, layer ? -3 : -5}; int c = layer ? Near : Far;
                for (size_t i = 0; i + 1 < v.size(); i++) {
                    P p = v[i], q = v[i + 1]; float f = floor((p.x + q.x) / 2), low = std::min(p.y, q.y); d.y = f;
                    if (p.y != q.y) d.tri({p.x, low - 1}, {q.x, low - 1}, p.y > q.y ? p : q, c, 5);
                    d.rect((p.x + q.x) / 2, low / 2 - 20, q.x - p.x + 3, low + 40, c, 5); d.rect(q.x, q.y / 2 - 21.5f, 3, q.y + 37, c, 5);
                    // The bands keep their distance, so they meet in the half of every angle.
                    auto dir = [&](size_t k) { P a = v[k], b = v[k + 1]; return a.y == b.y ? 0.f : b.y > a.y ? 1.f : -1.f; };
                    auto off = [&](size_t k, float o) { float a = k ? dir(k - 1) : dir(k), b = k + 1 < v.size() ? dir(k) : a; P m = v[k]; if (a == b) return a ? P{m.x + a * o * .707f, m.y - o * .707f} : P{m.x, m.y - o}; if (a && b) return P{m.x, m.y - o * 1.414f}; return P{m.x + (a + b) * o * .414f, m.y - o}; };
                    for (int j = 0; j < 3; j++) { float t = std::array{9.f, 5.f, 2.4f}[j], o = std::array{4.5f, 20.f, 30.f}[j]; P a = off(i, o), b = off(i + 1, o); float l = std::hypot(b.x - a.x, b.y - a.y), e = t * .22f; if ((b.x - a.x) < 1) continue; d.bar(a.x - (b.x - a.x) / l * e, a.y - (b.y - a.y) / l * e, b.x + (b.x - a.x) / l * e, b.y + (b.y - a.y) / l * e, t, j ? Detail : Main, 6 + j); }
                }
            }
            break; }
        default: break;
    }
}

// ---- what stands between the camera and the level ----
namespace {
// Stands on (0,0) and is about h high.
void prop(Hand d, Craft craft, float h, int slot, int zo, Rng& rng, bool hangs) {
    switch (craft) {
        case Craft::Tide:
            if (rng.next() < .5f && !hangs) { d.ribbon(8, Hand::spiral(0, h * .55f, h * .42f, h * .1f, 150, -200), h * .34f, 1.5f, slot, zo); d.tri({0, 0}, {h * .9f, 0}, {h * .2f, h * .6f}, slot, zo); d.rect(h * .2f, h * .08f, h * .9f, h * .2f, slot, zo); }
            else for (int i = 0; i < 3; i++) d.branch(rng, (i - 1) * h * .12f, 0, (i - 1) * 30.f, h * .46f, h * .12f, 1 + (i == 1), 26, slot, zo);
            break;
        case Craft::Abyss: for (int i = 0; i < 3; i++) { float u = (i - 1) * h * .26f, l = h * rng.range(.6f, 1.05f), p = rng.range(0, 6), a = rng.range(.08f, .16f) * h; auto way = [=](float t) { return P{u + std::sin(t * 5 + p) * a * t, l * t}; }; d.ribbon(5, way, h * .17f, 1.2f, slot, zo); for (int j = 1; j < 4; j++) { P q = way(j / 5.f); d.disc(q.x + h * .06f, q.y, h * .08f * (1.2f - j * .16f), h * .08f, slot, zo); } } break;
        case Craft::Cave: case Craft::Ice: { int n = hangs && craft == Craft::Ice ? 5 : 4; for (int i = 0; i < n; i++) { float u = (i - (n - 1) / 2.f) * h * .24f, l = h * rng.range(.45f, 1.05f); if (craft == Craft::Ice && hangs) d.spike(u, 0, h * .22f, l, 0, slot, zo); else d.crystal(u, 0, h * .28f, l, (i - (n - 1) / 2.f) * 17 + rng.range(-6, 6), slot, slot, zo); } if (craft == Craft::Ice && !hangs) d.disc(0, 0, h * 1.9f, h * .5f, slot, zo); break; }
        case Craft::Dragon: for (int i = 0; i < 3; i++) { float u = (i - 1) * h * .42f, l = h * (1.05f - i * .2f); d.ribbon(6, Hand::curve({u, 0}, {u - h * .3f, l * .7f}, {u + h * .34f, l}), h * .2f, 1, slot, zo); } break;
        case Craft::Jungle:
            if (hangs) for (int i = 0; i < 3; i++) { float u = (i - 1) * h * .3f, l = h * rng.range(.6f, 1.1f); d.ribbon(4, [=](float t) { return P{u + std::sin(t * 4 + i) * 4, l * t}; }, 2.4f, 1.4f, slot, zo); for (int j = 1; j < 5; j++) d.disc(u + (j % 2 ? 4 : -4), l * j / 5, h * .1f, h * .2f, slot, zo, j % 2 ? 40 : -40); }
            else for (int i = 0; i < 5; i++) { float r = (i - 2) * 30 + rng.range(-8, 8), l = h * rng.range(.75f, 1.05f); P e {std::sin(r * DEG) * l, std::cos(r * DEG) * l}; d.ribbon(6, [=](float t) { return P{e.x * t, e.y * t - std::abs(e.x) * .3f * t * t}; }, 2, 2, slot, zo); d.disc(e.x * .55f, e.y * .55f - std::abs(e.x) * .09f, h * .24f, l * .86f, slot, zo, r + (r > 0 ? 7 : -7)); }
            break;
        case Craft::Eclipse: { float a = rng.range(.6f, 1), w = h * 1.7f; auto way = [=](float t) { return P{(t - .5f) * w, std::sin(t * PI) * h * .72f * a}; }; d.ribbon(8, way, h * .13f, h * .08f, slot, zo); for (int i = 1; i < 9; i++) { P p = way(i / 9.f); float r = (i % 2 ? 0 : 180) + (i - 4.5f) * 13 + rng.range(-14, 14); d.spike(p.x, p.y, h * .1f, h * rng.range(.24f, .38f), r, slot, zo); } break; }
        case Craft::Lava: { for (int i = 0; i < 4; i++) d.spike((i - 1.5f) * h * .38f, -2, h * .56f, h * rng.range(.5f, 1.05f), rng.range(-12, 12), slot, zo); if (!hangs) { float u = rng.range(-.3f, .3f) * h; d.ribbon(3, [=](float t) { return P{u + std::sin(t * 7) * 3, h * .06f + t * h * .4f}; }, 2.6f, .5f, Main, zo + 1); } break; }
        case Craft::Storm: d.branch(rng, 0, 0, rng.range(-10, 10), h * .42f, h * .13f, 3, 30, slot, zo); break;
        case Craft::Relic: if (hangs) { d.chain(0, 0, h * .6f, 7, slot, zo); d.quad({-h * .1f, h * .6f}, {h * .1f, h * .6f}, {h * .2f, h * .72f}, {-h * .2f, h * .72f}, slot, zo); d.rect(0, h * .82f, h * .3f, h * .22f, slot, zo); d.gem(0, h * .82f, h * .1f, h * .15f, (slot == Frame ? int(Accent) : int(Shade)), zo + 1); d.rect(0, h * .95f, h * .4f, h * .06f, slot, zo); d.tri({-h * .14f, h * .97f}, {h * .14f, h * .97f}, {0, h * 1.1f}, slot, zo); } else { float x = 0; for (int i = 0; i < 4; i++) { float w = h * rng.range(.3f, .5f), t = h * rng.range(.3f, 1); d.rect(x - h * .7f + w / 2, t / 2, w, t, slot, zo, rng.range(-5, 5)); x += w * .95f; } } break;
        case Craft::Space: if (rng.next() < .45f) break; h *= .8f; for (int j = 0; j < 2; j++) { float s = h * (j ? .42f : .7f), u = j ? h * .6f : 0; for (int i = 0; i < 6; i++) { float a = i * 60 * DEG, b = a + 60 * DEG, m = s * (.86f + .16f * (i % 3)), n = s * (.86f + .16f * ((i + 1) % 6 % 3)); d.tri({u, s * .3f}, {u + std::sin(a) * m, s * .3f + std::cos(a) * m}, {u + std::sin(b) * n, s * .3f + std::cos(b) * n}, slot, zo); } } break;
        case Craft::City: if (hangs) { d.rect(0, h * .4f, 1.6f, h * .8f, slot, zo); d.tri({-11, h * .95f}, {11, h * .95f}, {0, h * .7f}, slot, zo); d.disc(0, h * .97f, 8, 6, (slot == Frame ? int(Accent) : int(Shade)), zo + 1); d.light(0, h, 56, Glow, zo); } else { float w = h * 1.5f; d.rect(0, h * .55f, w, 2.6f, slot, zo); d.rect(0, h * .3f, w, 1.8f, slot, zo); for (int i = 0; i < 6; i++) d.rect((i - 2.5f) * w / 5.2f, h * .28f, 2, h * .56f, slot, zo); if (rng.next() < .4f) { d.rect(0, h * .4f, h * .6f, h * .8f, slot, zo); d.rect(0, h * .8f, h * .7f, 3, slot, zo); } } break;
        case Craft::Furnace: if (hangs) { d.chain(0, 0, h * .78f, 8, slot, zo); d.ribbon(6, Hand::spiral(0, h * .95f, h * .13f, h * .13f, 180, 430), h * .09f, 2, slot, zo); } else { d.lattice(0, -2, h * .42f, h * .95f, 3.6f, slot, zo); d.a += .9f; d.rect(0, h * .3f, 7, h * .9f, slot, zo); } break;
        case Craft::Circuit: if (hangs) for (int i = 0; i < 4; i++) { float u = (i - 1.5f) * h * .17f, l = h * rng.range(.4f, .95f); d.rect(u, l / 2, 2.6f, l, slot, zo); d.rect(u, l, 8, 9, slot, zo); d.rect(u, l + 6, 2, 5, i % 3 || slot != Frame ? slot : int(Accent), zo + 1); } else { float u = -h * .5f; for (int i = 0; i < 4; i++) { float w = h * rng.range(.16f, .4f), l = 9 * std::round(h * rng.range(.25f, .85f) / 9); d.rect(u + w / 2, l / 2, w + .5f, l, slot, zo); if (i % 2) { d.rect(u + w / 2, l + 9, 2, 20, slot, zo); d.rect(u + w / 2, l + 20, 4, 4, (slot == Frame ? int(Accent) : int(Shade)), zo + 1); } u += w; } } break;
        case Craft::Gem: { float w = h * rng.range(1.1f, 1.5f), m = rng.range(-.12f, .12f) * w; P top {m, h}, l {-w / 2, 0}, r {w / 2, 0}, a {-w * .34f, h * .6f}, b {w * .36f, h * .5f}, c {m * .4f, h * .38f}; d.tri(l, a, c, slot, zo); d.tri(a, top, c, slot == Frame ? int(Near) : int(Far), zo); d.tri(top, b, c, slot, zo); d.tri(b, r, c, slot, zo); d.tri(l, c, r, slot, zo); break; }
        case Craft::Midnight: for (int i = 0; i < 4; i++) d.spike((i - 1.5f) * h * .26f, -3, h * .24f, h * (i == 1 ? 1.1f : rng.range(.5f, .85f)), 24, slot, zo); break;
        default: break;
    }
}

bool wild(Craft c) { return grown(c) || c == Craft::Storm || c == Craft::Eclipse; }

// Ground that runs through the whole picture behind the level. dir: 1 rises from below, -1 hangs from above.
void land(Pen& pen, Craft craft, int layer, float dir, int thrift, Rng rng) {
    int body = layer ? Near : Far, lit = layer ? Far : Near, z = layer ? -3 : -5, zo = layer ? 11 : 17;
    float lo = layer ? (dir > 0 ? 14.f : 10.f) : (dir > 0 ? 46.f : 34.f), hi = layer ? (dir > 0 ? 62.f : 44.f) : (dir > 0 ? 104.f : 62.f), seed = rng.range(0, 99);
    auto edge = [&](float x) { return dir > 0 ? pen.floor(x) - 8 : pen.ceiling(x) + 8; };
    // Slow hills with a faster line on top, so nothing repeats in sight.
    auto high = [&](float x) { float n = .5f + .27f * std::sin(x * .0071f + seed) + .16f * std::sin(x * .0193f + seed * 2.3f) + .1f * std::sin(x * .047f + seed * .7f); return lo + (hi - lo) * std::clamp(n, 0.f, 1.f); };
    Hand d {pen, 0, 0, 1, z};
    if (wild(craft)) {
        P last {-60, edge(-60) + dir * high(-60)};
        for (float x = -60; x < pen.length;) {
            float w = rng.range(34, 74) * (thrift > 3 ? 2.4f : 1), e = edge(x), f = edge(x + w); P q {x + w, f + dir * (high(x + w) + rng.range(-9, 9))};
            if (std::abs(f - e) > 60) { x += w; last = {x, f + dir * high(x)}; continue; }
            {
                float low = dir > 0 ? std::min(last.y, q.y) : std::max(last.y, q.y), foot = (dir > 0 ? std::min(e, f) : std::max(e, f)) - dir * 30;
                d.rect(x + w / 2, (low + foot) / 2, w + .8f, std::abs(low - foot), body, zo);
                bool up = (q.y - last.y) * dir > 0; d.tri({up ? q.x + .4f : last.x - .4f, low}, {up ? last.x - .4f : q.x + .4f, low}, {up ? q.x + .4f : last.x - .4f, up ? q.y : last.y}, body, zo);
            }
            float l = std::hypot(q.x - last.x, q.y - last.y), nx = (q.y - last.y) / l, ny = -(q.x - last.x) / l; if (ny * dir > 0) { nx = -nx; ny = -ny; }
            // Every place is made of something else, the light touches its edge.
            auto at = [&](float t, float o) { return P{last.x + (q.x - last.x) * t + nx * o, last.y + (q.y - last.y) * t + ny * o}; };
            float deep = high(x) - 6; int many = thrift ? 1 : layer ? 2 : 1; if (thrift > 1 && !layer) { last = q; x += w; continue; }
            auto rimmed = [&](float t) { if (layer) d.bar(last.x, last.y, q.x, q.y, t, Shade, zo + 2); };
            switch (craft) {
                case Craft::Jungle:
                    for (int k = 0; k < 3; k++) { P p = at((k + rng.range(.1f, .9f)) / 3, 1); float r = rng.range(14, 30); d.disc(p.x, p.y, r * 1.5f, r, body, zo); if (layer && k != 1) d.disc(p.x - r * .16f, p.y - ny * r * .16f, r * .9f, r * .5f, k ? Shade : lit, zo + 1); }
                    if (!thrift && deep > 24) { P p = at(.5f, rng.range(16, 28)); for (int k = 0; k < 3; k++) d.disc(p.x + (k - 1) * 7, p.y, 5, 11, lit, zo + 1, (k - 1) * 40.f); }
                    break;
                case Craft::Tide: case Craft::Abyss:
                    for (int k = 0; k < 2; k++) { P p = at(rng.range(0, 1), 3); float r = rng.range(16, 34); d.disc(p.x, p.y, r * 1.3f, r, body, zo); }
                    for (int k = 0; k < many; k++) { float o = rng.range(9, 32), r = rng.range(4, 12); if (o + r > deep) continue; P p = at(rng.range(.05f, .95f), o); d.disc(p.x, p.y, r * 1.2f, r, lit, zo + 1); d.disc(p.x + r * .1f, p.y - r * .1f, r * .75f, r * .6f, body, zo + 2); }
                    break;
                case Craft::Cave: case Craft::Ice: case Craft::Gem: {
                    rimmed(1.6f); float o = std::min(deep, rng.range(16, 44)); P m = at(rng.range(.3f, .7f), o); d.tri(last, q, m, rng.next() < .55f ? lit : body, zo + 1);
                    if (!thrift && deep > 30 && craft != Craft::Gem) { P a = at(rng.range(.1f, .5f), o + 5), b = at(rng.range(.6f, 1), o * .8f + 3), c = at(.5f, o + rng.range(16, 26)); d.tri(a, b, c, lit, zo + 1); }
                    break; }
                case Craft::Dragon:
                    for (int k = 0; k < many; k++) for (int c = 0; c < 2; c++) { float o = 7 + k * 11.f, r = w * .56f; if (o > deep) break; P p = at((c + (k % 2 ? .5f : .1f)) * .5f, o); d.disc(p.x, p.y, r, 13, lit, zo + 1); d.disc(p.x, p.y + 2.6f * dir, r - 3, 12, body, zo + 1); }
                    break;
                case Craft::Lava:
                    rimmed(1.4f); d.spike(at(.5f, 4).x, at(.5f, 4).y, w * .8f, rng.range(12, 34), dir > 0 ? rng.range(-14, 14) : 180 + rng.range(-14, 14), body, zo);
                    if (layer && rng.next() < .45f && !thrift) { P a = at(rng.range(.2f, .8f), 2), b = at(rng.range(0, 1), 14), c = at(rng.range(0, 1), 30); d.bar(a.x, a.y, b.x, b.y, 2.4f, Main, zo + 2); d.bar(b.x, b.y, c.x, c.y, 1.5f, Main, zo + 2); d.disc(b.x, b.y, 2.4f, 2.4f, Edge, zo + 2); }
                    else { P a = at(.1f, 3), b = at(.6f, 3), c = at(.4f, std::min(deep, 24.f)); d.tri(a, b, c, lit, zo + 1); }
                    break;
                case Craft::Eclipse: rimmed(1.4f); for (int k = 0; k < 2; k++) { P p = at(rng.range(.1f, .9f), 2); d.spike(p.x, p.y, rng.range(5, 11), rng.range(10, 30), (dir > 0 ? 0 : 180) + rng.range(-30, 30), body, zo); } break;
                default: for (int k = 0; k < many; k++) { float o = 6 + k * 9.f; if (o > deep) break; P a = at(k * .12f, o), b = at(1 - (2 - k) * .1f, o); d.bar(a.x, a.y, b.x, b.y, 3.4f - k * .8f, lit, zo + 1); } rimmed(1.4f); break;
            }
            last = q; x += w;
        }
    } else for (float x = -60; x < pen.length;) {
        // Built: steps, panels, lines of light.
        float w = 15 * std::round(rng.range(2, 6) * (thrift > 3 ? 2 : 1)), h = 15 * std::round(high(x) / 15), e = edge(x + w / 2);
        d.rect(x + w / 2, e + dir * (h / 2 - 15), w + .8f, h + 30, body, zo); if (layer) d.rect(x + w / 2, e + dir * h, w, 1.8f, Shade, zo + 2);
        if (!thrift && h > 26) {
            int k = rng.pick(4);
            if (k == 0) { d.rect(x + w / 2, e + dir * (h - 14), w - 12, 12, lit, zo + 1); d.rect(x + w / 2, e + dir * (h - 14), w - 15, 9, body, zo + 2); }
            else if (k == 1) for (float u = 8; u < w - 5; u += 9) d.rect(x + u, e + dir * (h - 13), 4, 12, lit, zo + 1);
            else if (k == 2) for (int i = 0; i < 3; i++) d.rect(x + w / 2, e + dir * (h - 9 - i * 6), w - 12, 2, lit, zo + 1);
            else { d.rect(x + w / 2, e + dir * (h - 12), 9, 9, lit, zo + 1); d.rect(x + w / 2, e + dir * (h - 12), 4, 4, layer ? int(Accent) : body, zo + 2); }
        }
        x += w;
    }
    if (thrift > 2 || (thrift > 1 && !layer)) return;
    for (float x = rng.range(0, 60); x < pen.length; x += (layer ? rng.range(90, 200) : rng.range(130, 270)) * (thrift ? 2 : 1)) {
        float h = layer ? rng.range(22, 58) : rng.range(34, 78); Hand p {pen, x, edge(x) + dir * (high(x) - 7), 1, z, dir > 0 ? 0 : PI, rng.next() < .5f};
        prop(p, craft, h, body, zo, rng, dir < 0);
    }
}
} // namespace

void drawCraftFront(Pen& pen, Craft craft, std::function<float(float, float, bool)> const& room, int thrift) {
    auto rng = pen.rng;
    // room: how far it may reach into the screen between two places, from its lower or upper edge.
    // The mass they all belong to: black at the edge of the screen, it dissolves towards the level.
    if (craft != Craft::Flat) for (bool top : {false, true}) {
        std::vector<float> r; float o = thrift > 3 ? 60 : 30;
        for (float x = 0; x < pen.length; x += o) r.push_back(std::clamp(room(x, x + o, top), 0.f, 62.f));
        // Where the screen edge moves it starts from nothing, so that no step shows.
        auto side = [&](size_t i) { float x = (i + .5f) * o; return top ? pen.ceiling(x) : pen.floor(x); };
        for (size_t i = 1; i < r.size(); i++) if (std::abs(side(i) - side(i - 1)) > 12) r[i] = r[i - 1] = 0;
        for (size_t i = 1; i < r.size(); i++) r[i] = std::min(r[i], r[i - 1] + o * 7 / 30);
        for (size_t i = r.size(); i-- > 1;) r[i - 1] = std::min(r[i - 1], r[i] + o * 7 / 30);
        for (size_t i = 0; i < r.size(); i++) { float x = (i + .5f) * o, e = top ? pen.ceiling(x) : pen.floor(x); if (r[i] > 8) pen.fade(x, top ? e + 4 - r[i] : e - 4, o, r[i], Frame, 9, 17, top); }
    }
    for (int layer = thrift > 1; layer < 2; layer++) for (bool top : {false, true}) for (float x = layer ? 0.f : 40.f; x < pen.length; x += rng.range(54, 104) * (thrift > 3 ? 5 : thrift > 2 ? 3 : thrift ? 1.8f : layer ? 1 : 1.8f)) {
        bool group = std::sin(x * .011f + (top ? 2 : 0)) + std::sin(x * .0047f) > (layer ? -.3f : -.7f);     // thick in some places, open in others
        float h = group ? rng.range(40, 76) : rng.range(18, 32);
        if (!layer) h *= 1.25f;
        h = std::min(h, room(x - h * .6f, x + h * .6f, top)); if (h < 12) continue;
        float edge = top ? pen.ceiling(x) : pen.floor(x);
        Hand d {pen, x, edge + (top ? 4 : -4), 1, 9, top ? PI : 0, rng.next() < .5f};
        d.a += rng.range(-.1f, .1f);
        prop(d, craft, h, layer ? Frame : Near, layer ? 20 : 18, rng, top);
    }
}

void drawCraftLand(Pen& pen, Craft craft, int layer, int thrift) {
    if (craft == Craft::Flat || craft == Craft::Diorama || craft == Craft::None) return;
    for (float dir : {1.f, -1.f}) land(pen, craft, layer, dir, thrift, Rng{pen.rng.s + unsigned(layer * 2 + (dir > 0)) * 977 + unsigned(craft) * 7919});
}

} // namespace deco
