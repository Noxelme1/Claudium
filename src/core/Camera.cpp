// Where the player goes and what the screen shows there. Blocks often reach far out of the picture, so the deco follows this.
#include "Deco.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace deco {
namespace {

constexpr float C = 30, SCREEN = 320, GROUND = 90;     // GD shows 320 units, 90 of them are ground at the start

// Height of the area the camera locks to, 0: it follows the player.
float roomOf(int id) {
    switch (id) {
        case 13: case 111: case 660: case 1933: return 300;     // ship, ufo, wave, swing
        case 47: return 240;                                    // ball
        case 1331: return 270;                                  // spider
        default: return -1;
    }
}
float roomBase(LayoutObject const& o) { return std::max(0.f, std::floor((o.y - roomOf(o.id) / 2) / C) * C); }
bool follows(int id) { return id == 12 || id == 745; }          // cube, robot
bool isPortal(int id) { return roomOf(id) > 0 || follows(id) || (id >= 10 && id <= 11) || id == 99 || id == 101 || id == 45 || id == 46 || id == 286 || id == 287 || id == 747 || id == 2064 || id == 2902 || id == 2926; }
bool teleports(int id) { return id == 747 || id == 2064 || id == 2902; }

struct Column {
    float room = 0, base = 0;           // of the game mode
    bool flipped = false, jump = false; // jump: a teleport, the height may change at will
    std::vector<int> portals, helpers;  // rows
};

} // namespace

Camera findCamera(Layout const& in) {
    if (!in.camera.path.empty()) return in.camera;
    Camera cam;
    int n = std::max(1, int(in.length() / C) + 14);
    float top = 0;
    for (auto& o : in.objects) if (o.kind != Kind::Other && o.kind != Kind::Decor && o.kind != Kind::Filler) top = std::max(top, o.y + o.h / 2);
    int rows = std::clamp(int(top / C) + 8, 14, 400);

    // What stands in the way.
    std::vector<uint8_t> grid(size_t(n) * rows, 0);         // 1 solid, 2 deadly
    std::vector<Column> cols(n);
    auto at = [&](int x, int y) -> uint8_t& { return grid[size_t(x) * rows + y]; };
    std::vector<LayoutObject const*> portals;
    for (auto& o : in.objects) {
        int cx = int(std::floor(o.x / C)), cy = int(std::floor(o.y / C));
        if (cx < 0 || cx >= n || cy >= rows) continue;
        cy = std::max(0, cy);
        if (o.kind == Kind::Solid || o.kind == Kind::Slope || o.kind == Kind::Hazard) {
            int l = std::max(0, int(std::floor((o.x - o.w / 2 + 8) / C))), r = std::min(n - 1, int(std::floor((o.x + o.w / 2 - 8) / C)));
            int b = std::max(0, int(std::floor((o.y - o.h / 2 + 8) / C))), t = std::min(rows - 1, int(std::floor((o.y + o.h / 2 - 8) / C)));
            if (o.kind == Kind::Hazard || l > r) { l = std::min(l, cx); r = std::max(r, cx); }
            if (o.kind == Kind::Hazard || b > t) { b = std::min(b, cy); t = std::max(t, cy); }
            for (int x = l; x <= r; x++) for (int y = b; y <= t; y++) {
                if (o.kind == Kind::Hazard) at(x, y) = std::max<uint8_t>(at(x, y), 2);
                else if (o.kind == Kind::Solid) at(x, y) = 1;
            }
        } else if (o.kind == Kind::Interactive || o.kind == Kind::Speed) {
            if (o.kind == Kind::Speed || isPortal(o.id)) { cols[cx].portals.push_back(cy); portals.push_back(&o); }
            else cols[cx].helpers.push_back(cy);
        }
    }
    std::sort(portals.begin(), portals.end(), [](auto a, auto b) { return a->x < b->x; });
    float room = in.startRoom, base = 0;
    bool flipped = false;
    size_t next = 0;
    for (int x = 0; x < n; x++) {
        for (; next < portals.size() && portals[next]->x < (x + 1) * C; next++) {
            int id = portals[next]->id;
            if (roomOf(id) > 0) { room = roomOf(id); base = roomBase(*portals[next]); }
            if (follows(id)) room = 0;
            if (id == 10) flipped = false;
            if (id == 11) flipped = true;
            if (teleports(id)) cols[x].jump = true;
        }
        cols[x].room = room;
        cols[x].base = base;
        cols[x].flipped = flipped;
    }

    // The cheapest way through the level: out of the blocks, through the portals, past the orbs, close to something to stand on.
    constexpr float FAR_OFF = 1e12f;
    std::vector<float> cost(rows, FAR_OFF), after(rows);
    std::vector<int16_t> from(size_t(n) * rows, 0);
    for (int y = 0; y < rows; y++) cost[y] = std::min(y * 4.f, 40.f);
    // Is there any of the level on screen? An empty sky or ground is hardly the way.
    std::vector<int> count(size_t(n + 1) * (rows + 1), 0);
    auto sums = [&](int x, int y) -> int& { return count[size_t(std::clamp(x, 0, n)) * (rows + 1) + std::clamp(y, 0, rows)]; };
    for (int x = 0; x < n; x++) for (int y = 0; y < rows; y++) {
        int here = at(x, y) != 0;
        for (auto* list : {&cols[x].portals, &cols[x].helpers}) here += int(std::count(list->begin(), list->end(), y));
        sums(x + 1, y + 1) = here + sums(x, y + 1) + sums(x + 1, y) - sums(x, y);
    }
    auto inside = [&](int l, int b, int r, int t) { return sums(r + 1, t + 1) - sums(l, t + 1) - sums(r + 1, b) + sums(l, b); };
    auto empty = [&](int x, int y, int w, int h) { return inside(x - w, y - h, x + w, y + h) == 0; };
    std::vector<int> under(rows), over(rows);
    for (int x = 0; x < n; x++) {
        auto& c = cols[x];
        for (int y = 0, d = 0; y < rows; y++) { d = at(x, y) == 1 ? 0 : d + 1; under[y] = d; }                       // the ground counts
        for (int y = rows - 1, d = 40; y >= 0; y--) { d = at(x, y) == 1 ? 0 : d + 1; over[y] = d; }
        for (int y = 0; y < rows; y++) {
            float best = FAR_OFF; int who = y;
            int reach = c.jump ? rows : 3;
            for (int p = std::max(0, y - reach); p <= std::min(rows - 1, y + reach); p++) {
                float v = cost[p] + (c.jump ? std::min(2.f, std::abs(p - y) * .3f) : std::abs(p - y) * .35f);
                if (v < best) { best = v; who = p; }
            }
            float here = 0;
            bool stands = false;
            if (at(x, y) == 1) here = 13;
            else if (at(x, y) == 2) here = 4.5f;
            else if (c.room > 0) here = std::min(1.5f, std::max(0.f, 3.f - float(std::min(under[y], over[y]))) * .25f);   // flying keeps to the middle
            else {
                int a = std::max(0, (c.flipped ? over[y] : under[y]) - 1), b = std::max(0, (c.flipped ? under[y] : over[y]) - 1);
                here = std::min({a * .28f, 2.f + b * .28f, 3.f});
                stands = a < 2;
            }
            here = std::min(here, 40.f);
            if (empty(x, y, 6, 5)) here = std::max(here, 7.f);
            if (c.room > 0) here += 6 * std::min(3.f, std::max({0.f, (c.base - y * C) / C, ((y + 1) * C - c.base - c.room) / C}));
            // The way leads through the level, not along below it or above it.
            else {
                if (y > 9 && inside(x - 4, y - 9, x + 4, y - 1) == 0) here += 5;
                if (y > 4 && inside(x - 4, y + 1, x + 4, y + 9) == 0) here += c.room > 0 ? 2.f : stands ? (y > 14 ? .3f : 1.2f) : 3.f;
            }
            auto wants = [&](std::vector<int> const& list, float weight) {
                if (list.empty()) return;
                int d = 99;
                for (int r : list) d = std::min(d, std::abs(r - y));
                here += std::min(5, std::max(0, d - 1)) * weight;
            };
            wants(c.portals, 5);
            wants(c.helpers, .8f);
            after[y] = best + here;
            from[size_t(x) * rows + y] = int16_t(who);
        }
        cost.swap(after);
    }
    cam.path.assign(n, 15);
    int y = int(std::min_element(cost.begin(), cost.end()) - cost.begin());
    for (int x = n - 1; x >= 0; x--) { cam.path[x] = y * C + 15; y = from[size_t(x) * rows + y]; }

    // Where the player really was in the last playtest.
    std::vector<std::array<float, 2>> sum(n, {0, 0});
    for (auto& p : in.trail) if (p.x >= 0 && p.x < n * C) { auto& s = sum[int(p.x / C)]; s[0] += p.y; s[1]++; }
    for (int x = 0; x < n; x++) if (sum[x][1] > 0) { cam.path[x] = std::max(0.f, sum[x][0] / sum[x][1]); cam.known++; }

    // The way is a guess. Where the player walks, both sides of a platform could be meant, whatever the guess says.
    constexpr float ANY = 1e6f;
    cam.roof.assign(n, -ANY); cam.floor.assign(n, ANY);
    for (int x = 0; x < n; x++) {
        auto& c = cols[x];
        if (sum[x][1] > 0 || c.room >= 300) continue;                            // played, or flying
        if (c.room > 0) { cam.roof[x] = c.base + c.room - 16; cam.floor[x] = c.base + 16; }     // ball and spider use both sides
        else if (c.flipped) cam.floor[x] = -ANY;
        else cam.roof[x] = ANY;
    }

    // The camera of the game: locked to the room of a portal, or moving as soon as the player leaves the middle.
    auto& view = cam.view;
    view.resize(n);
    float v = in.startRoom > 0 ? in.startRoom / 2 - SCREEN / 2 : -GROUND, lock = in.startRoom > 0 ? v : -1e9f;
    next = 0;
    for (int x = 0; x < n; x++) {
        for (; next < portals.size() && portals[next]->x < (x + 1) * C; next++) {
            auto& o = *portals[next];
            if (std::abs(o.y - cam.path[x]) > 110) continue;                 // not on the way
            if (follows(o.id)) lock = -1e9f;
            if (float h = roomOf(o.id); h > 0) lock = roomBase(o) + h / 2 - SCREEN / 2;
        }
        float want = lock > -1e8f ? lock : std::clamp(v, cam.path[x] - 195, cam.path[x] - 105);
        if (lock > -1e8f && std::abs(cam.path[x] - (lock + SCREEN / 2)) > 200) want = cam.path[x] - SCREEN / 2;     // no portal can explain this
        want = std::max(want, -GROUND);
        bool leap = x && std::abs(cam.path[x] - cam.path[x - 1]) > 130;       // a teleport takes the camera along
        v = leap || x == 0 ? want : v + std::clamp(want - v, -45.f, 45.f);
        view[x] = v;
    }

    // An object at x is on screen while the player goes from 370 before it to 190 behind it. Mostly it is seen when he is near.
    cam.low.resize(n); cam.high.resize(n); cam.bottom.resize(n);
    for (int x = 0; x < n; x++) {
        float lo = 1e9f, hi = -1e9f, total = 0, weight = 0;
        for (int d = -12; d <= 6; d++) {
            float s = view[std::clamp(x + d, 0, n - 1)], w = d < -8 || d > 4 ? .4f : 1;
            lo = std::min(lo, s); hi = std::max(hi, s);
            total += s * w; weight += w;
        }
        cam.low[x] = lo; cam.high[x] = hi + SCREEN; cam.bottom[x] = total / weight;
    }
    return cam;
}

} // namespace deco
