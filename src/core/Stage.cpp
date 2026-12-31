#include "Stage.hpp"
#include <queue>

namespace deco {
namespace {
std::string num(float v) { char b[32]; std::snprintf(b, sizeof b, "%.3f", v); return b; }
constexpr float SLOWEST = 245;      // units per second, for how long something has to keep moving
}

Corner Stage::shown(Corner c) const {
    float l = stretch(c.depth), mid = (std::floor(c.x / l) + .5f) * l, f = SCALE[c.depth];
    return {c.x * f + mid * (1 - f), c.y * f + eye(mid) * (1 - f), c.depth};
}

int Stage::mover(Depth d, float x) {
    int n = int(std::floor(x / stretch(d)));
    auto [it, fresh] = movers.try_emplace({d, n}, 0);
    if (fresh && next < groups.size()) it->second = groups[next++];
    return it->second;
}

int Stage::corner(Corner c, std::string const& carry) {
    auto k = std::to_string(int(std::round(c.x * 4))) + "/" + std::to_string(int(std::round(c.y * 4))) + "/" + std::to_string(c.depth) + "/" + carry;
    if (auto it = corners.find(k); it != corners.end()) return it->second;
    std::string g;
    if (c.depth != FRONT) { int m = mover(c.depth, c.x); if (!m) return 0; g = "." + std::to_string(m); }
    if (next >= groups.size()) return 0;
    int id = groups[next++];
    auto p = c.depth == FRONT ? c : shown(c);
    things.push_back({916, p.x, p.y, 0, .1f, .1f, -1, -1, 1, 0, "135,1,121,1,64,1,67,1", 0, std::to_string(id) + g + (carry.empty() ? "" : "." + carry)});
    return corners[k] = id;
}

void Stage::put(Out o, Depth d) {
    if (d != FRONT) {
        int m = mover(d, o.x);
        if (!m) return;
        auto p = shown({o.x, o.y, d});
        o.x = p.x; o.y = p.y; o.sx *= SCALE[d]; o.sy *= SCALE[d];
        o.carry = std::to_string(m) + (o.carry.empty() ? "" : "." + o.carry);
    }
    things.push_back(std::move(o));
}

bool Stage::side(Corner a0, Corner b0, Corner a1, Corner b1, int from, int to, int layer, int order, Sight sight, std::string const& carry) {
    constexpr size_t RESERVE = 40;      // movers that are still to come
    if (left() < 4 + RESERVE) return false;
    Face f {{corner(a0, carry), corner(a1, carry), corner(b0, carry), corner(b1, carry)}, from, to, layer, order, 1e9f, -1e9f};
    for (int c : f.corner) if (!c) return false;
    for (auto& c : {a0, b0, a1, b1}) {
        float reach = (HALF + 40) / SCALE[c.depth];
        f.start = std::min(f.start, c.x - reach);
        f.end = std::max(f.end, c.x + reach);
    }
    if (sight == Sight::After) f.start = std::min(a0.x, b0.x) - 12;
    if (sight == Sight::Before) f.end = std::max(a0.x, b0.x) + 12;
    faces.push_back(f);
    return true;
}

std::vector<Out> Stage::finish() {
    auto out = std::move(things);
    int row = 0;
    auto trigger = [&](int id, float x, int from, int to, std::string extra) {
        out.push_back({id, std::max(0.f, x), -150.f - row++ % 20 * 15, 0, .5f, .5f, from, to, 1, 0, std::move(extra)});
    };
    for (auto& [key, group] : movers) {
        if (!group) continue;
        auto d = Depth(key.first);
        float l = stretch(d), k = 1 - SCALE[d], mid = (key.second + .5f) * l, reach = (HALF + 50) / SCALE[d];
        // At the start of a level the camera waits until the player has caught up.
        float x = std::max(0.f, key.second * l - reach - AHEAD), middle = std::max(x + AHEAD, HALF - .5f);
        auto head = "36,1,51," + std::to_string(group) + ",30,0,85,2,";
        trigger(901, x, -1, -1, head + "28," + num((middle - mid) * k) + ",29," + num((eye(middle) - eye(mid)) * k) + ",10,0");
        trigger(901, x, -1, -1, head + "28,0,29,0,10," + num((l + 2 * reach) / SLOWEST + 1) + ",141,1,142,1,143," + num(k) + ",144," + num(k));
    }
    // A gradient lives on a numbered layer, there are 999. The numbers of the ones that went by are used again.
    std::stable_sort(faces.begin(), faces.end(), [](auto& a, auto& b) { return a.start < b.start; });
    std::priority_queue<std::pair<float, int>, std::vector<std::pair<float, int>>, std::greater<>> busy;
    int fresh = 999;
    for (auto& f : faces) {
        int id;
        if (!busy.empty() && busy.top().first < f.start - 30) { id = busy.top().second; busy.pop(); }
        else if (fresh > 0) id = fresh--;
        else continue;
        busy.push({f.end, id});
        std::string s = "36,1,202," + std::to_string(f.layer);
        for (int i = 0; i < 4; i++) s += "," + std::to_string(203 + i) + "," + std::to_string(f.corner[i]);
        trigger(2903, f.start - AHEAD, f.from, f.to, s + ",207,1,209," + std::to_string(id) + ",456,1");
        out.back().zo = f.order;
    }
    return out;
}

void drawDepth(Stage& stage, Pen& pen, Plan const& plan, std::vector<Rim> rims, std::vector<SpikeSpot> const& spikes, std::function<bool(float)> const& ground) {
    using P = Pen::P;
    float len = stage.length;
    auto rng = pen.rng;
    // Draws at a depth, z is the usual layer.
    auto at = [&](Depth d) { Pen p = pen; p.add = [&stage, d](Out o) { stage.put(std::move(o), d); }; return p; };
    auto deep = [](P p, Depth d) { return Corner{p.x, p.y, d}; };
    auto turn = [](float v, float l, int n) { return ((int(std::floor(v / l)) % n) + n) % n; };

    // ---- the blocks. The light comes from the upper left: tops are the brightest, right sides the darkest. ----
    if (rims.size() * 2 > stage.left() * 6 / 10) std::stable_sort(rims.begin(), rims.end(), [](auto& a, auto& b) { return std::hypot(a.b.x - a.a.x, a.b.y - a.a.y) > std::hypot(b.b.x - b.a.x, b.b.y - b.a.y); });
    for (auto& r : rims) {
        float l = std::hypot(r.b.x - r.a.x, r.b.y - r.a.y), ux = (r.b.x - r.a.x) / l, uy = (r.b.y - r.a.y) / l;
        bool up = r.ny > .3f, down = r.ny < -.3f, left = r.nx < 0;
        int from = up ? CapTop : down ? Frame : left ? Main : Detail, to = up ? CapDark : down ? Frame : left ? Detail : Frame;
        // What is nearer to the vanishing point hides what is further away from it.
        bool slab = r.thick < 0;      // around a portal, its front is drawn right on top of that
        int layer = slab ? 4 : up || down ? 5 : 6, order = up ? -5 + turn(r.a.y, 60, 5) : down ? -1 - turn(r.a.y, 60, 5) : left ? -1 - turn(r.a.x, 60, 5) : 0;
        auto sight = up || down ? Sight::Always : left ? Sight::Before : Sight::After;
        for (int i = 0, n = std::max(1, int(std::ceil(l / 420))); i < n; i++) {
            P p {r.a.x + ux * l * i / n, r.a.y + uy * l * i / n}, q {r.a.x + ux * l * (i + 1) / n, r.a.y + uy * l * (i + 1) / n};
            stage.side(deep(p, FRONT), deep(q, FRONT), deep(p, slab ? TOOTH : BLOCK), deep(q, slab ? TOOTH : BLOCK), from, to, layer, order, sight, r.carry);
        }
        // A shadow on the floor next to it.
        float low = std::min(r.a.y, r.b.y), high = std::max(r.a.y, r.b.y);
        if (plan.background && r.nx > .99f && low < 2 && low > -2 && ground(r.a.x) && r.carry.empty()) {
            float x = r.a.x, w = std::min(26 + (high - low) * .5f, 90.f);
            stage.side({x, 0}, {x + w, 0}, {x, 0, BLOCK}, {x + w * .8f, 0, BLOCK}, Texture, Texture, 4, 0);
        }
    }

    // ---- spikes: the front stays where the hitbox is, its two sides run back from it ----
    size_t step = 1;
    while (spikes.size() / step * 6 > stage.left() * 7 / 10) step++;
    for (size_t i = 0; i < spikes.size(); i += step) {
        auto& s = spikes[i];
        float a = s.rot * 3.14159265f / 180, sn = std::sin(a), cs = std::cos(a);
        auto w = [&](float u, float v) { return P{s.x + u * cs + v * sn, s.y + v * cs - u * sn}; };
        P tip = w(0, s.h / 2), foot[2] {w(-s.w / 2, -s.h / 2), w(s.w / 2, -s.h / 2)};
        if (foot[0].x > foot[1].x) std::swap(foot[0], foot[1]);
        // The one that looks to the middle of the screen lies on top.
        auto side = [&](P f, int from, int to, int order, Sight see) { stage.side(deep(tip, FRONT), deep(f, FRONT), deep(tip, TOOTH), deep(f, TOOTH), from, to, 6, order, see); };
        side(foot[0], Accent, Far, -5, Sight::Always); side(foot[1], Far, Near, -4, Sight::Always); side(foot[0], Accent, Far, -3, Sight::Before);
    }

    if (!plan.background) return;
    // ---- the floor: large tiles that run away to the back ----
    constexpr float TILE = 120;
    for (int i = 0; i * TILE < len + 300; i++) {
        float x = i * TILE;
        if (!ground(x) || !ground(x + TILE)) continue;
        for (int j = 0; j < 2; j++) { auto a = j ? BLOCK : FRONT, b = j ? LANE : BLOCK; bool odd = (i + j) % 2; stage.side({x, 0, a}, {x + TILE, 0, a}, {x, 0, b}, {x + TILE, 0, b}, odd ? CapTop : CapDark, odd ? CapDark : Haze, 4, -5); }
        // The plain behind it and the front of the ground.
        auto back = at(LANE);
        if (i % 2 == 0) { back.fade(x + TILE, 0, TILE * 2 + 1, 90, Haze, -3, -9); pen.rect(x + TILE, -5, TILE * 2, 10, CapDark, 9, 4); pen.rect(x + TILE, -11, TILE * 2, 2, Shade, 9, 4); }
    }

    // ---- solid bodies. f: the front, b: the back. They get paler the further away they are. ----
    auto box = [&](float x, float y, float w, float h, Depth f, Depth b, int zo, int layer = 4, int order = -4) {
        float l = x - w / 2, r = x + w / 2, t = y + h;
        bool near_ = f == FORE; int z = near_ ? 11 : -3;
        stage.side({l, t, f}, {r, t, f}, {l, t, b}, {r, t, b}, CapTop, CapDark, layer, order);
        if (!near_) stage.side({l, y, f}, {r, y, f}, {l, y, b}, {r, y, b}, Detail, Detail, layer, order);
        stage.side({l, y, f}, {l, t, f}, {l, y, b}, {l, t, b}, Main, near_ ? Detail : CapDark, layer, order + 1, Sight::Before);
        stage.side({r, y, f}, {r, t, f}, {r, y, b}, {r, t, b}, Detail, near_ ? Frame : Main, layer, order + 1, Sight::After);
        auto p = at(f); p.rect(x, y + h / 2, w, h, near_ ? Fill : CapDark, z, zo); p.rect(x, t - 1, w, 2, Edge, z, zo + 1);
        if (near_) p.fade(x, y, w, h * .8f, Shade, z, zo + 1);
    };
    auto roof = [&](float x, float y, float w, float h, Depth f, Depth b, Depth m, int order) {
        Corner tip {x, y + h, m}, l {x - w / 2, y, f}, r {x + w / 2, y, f};
        stage.side(tip, l, tip, {l.x, y, b}, Accent, Far, 4, order, Sight::Before); stage.side(tip, r, tip, {r.x, y, b}, Far, Near, 4, order, Sight::After); stage.side(l, r, tip, tip, Far, Accent, 4, order + 1);
    };
    // An opening with a round top, the wall is thick.
    auto door = [&](float x, float y, float w, float h, Depth f) { auto p = at(f); p.rect(x, y + (h - w / 2) / 2, w, h - w / 2, Main, -3, 5); p.disc(x, y + h - w / 2, w, Main, -3, 5); p.rect(x + w * .1f, y + (h - w / 2) / 2, w * .8f, h - w / 2, Texture, -3, 6); p.disc(x + w * .1f, y + h - w / 2, w * .8f, Texture, -3, 6); };

    int kind = rng.pick(4);
    for (float x = 60; x < len + 200; x += rng.range(210, 290)) {       // the middle of the screen when it is there
        bool land = ground(x) && ground(x - 90) && ground(x + 90);
        auto c = stage.place(x, 0, land ? 0 : rng.range(70, 210), CLOSE);
        float y = land ? 0 : c.y, k = rng.range(.85f, 1.2f);
        switch (kind = (kind + 1 + rng.pick(2)) % 4) {
            case 0:         // a tower of blocks
                box(c.x, y, 104 * k, 110 * k, CLOSE, DISTANT, 1); box(c.x + 8, y + 110 * k, 70 * k, 90 * k, CLOSE, DISTANT, 1, 4, -4); door(c.x, y, 34 * k, 66 * k, CLOSE); door(c.x + 8, y + 126 * k, 18 * k, 40 * k, CLOSE);
                roof(c.x + 8, y + 200 * k, 84 * k, 70 * k, CLOSE, DISTANT, MIDDLE, -2); break;
            case 1: {       // a gate
                float w = 34 * k, h = 170 * k; for (int e : {-1, 1}) box(c.x + e * 78 * k, y, w, h, CLOSE, MIDDLE, 1);
                box(c.x, y + h, 230 * k, 30 * k, CLOSE, MIDDLE, 3, 4, -2); break; }
            case 2:         // stairs
                for (int i = 0; i < 4; i++) box(c.x + (i - 1.5f) * 46 * k, y, 46 * k, (4 - i) * 38 * k, CLOSE, DISTANT, 1, 4, -4);
                roof(c.x - 69 * k, y + 152 * k, 34 * k, 60 * k, CLOSE, DISTANT, MIDDLE, -2); break;
            default:        // cubes in the air
                for (int i = 0; i < 3; i++) { auto q = stage.place(x, rng.range(-24, 24) + (i - 1) * 62.f, 190 + rng.range(-30, 70), CLOSE); float s = rng.range(34, 74); box(q.x, q.y, s, s, CLOSE, MIDDLE, 1); }
                break;
        }
    }

    // ---- in front of the level, along the lower edge of the screen ----
    if (!plan.thrift) for (float x = 330; x < len; x += rng.range(300, 460)) {
        if (!ground(x) || !ground(x - 200) || !ground(x + 200)) continue;
        for (int i = 0, n = 1 + rng.pick(3); i < n; i++) { auto c = stage.place(x, i * 54.f, rng.range(8, 40), FORE); box(c.x, c.y - 90, 36, 90, FORE, FRONT, 30, 12, -4); }
    }

    // ---- far away ----
    for (float x = 200; x < len + 400; x += 7200) { auto c = stage.place(x, 60, 235, STARS); auto p = at(STARS); float s = 1 / SCALE[STARS]; p.put(1886, c.x, c.y, 0, 6 * s, 6 * s, Light, Light, -5, 1); p.disc(c.x, c.y, 82 * s, Edge, -5, 2); }
    float peaks = 170 / SCALE[PEAKS];
    for (float x = -1400; x < len + 1400; x += peaks) {
        auto c = stage.place(std::clamp(x, 0.f, len), 0, -60, PEAKS); c.x = x;
        float w = rng.range(290, 460) / SCALE[PEAKS], h = rng.range(200, 300) / SCALE[PEAKS];
        at(PEAKS).peak(x, c.y, w, h, Haze, Haze, -5, 4);
        at(PEAKS).put(693, x + w / 4, c.y + h / 2, 90, h / 30, w / 60, Light, Light, -5, 5);
    }
}

} // namespace deco
