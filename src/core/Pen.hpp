// Shared by everything that draws.
#pragma once
#include "Deco.hpp"
#include <algorithm>
#include <cmath>
#include <functional>

namespace deco {

struct Rng {
    uint64_t s;
    float next() {
        s += 0x9E3779B97F4A7C15ull;
        uint64_t z = s;
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
        return float((z ^ (z >> 31)) >> 40) / float(1 << 24);
    }
    float range(float a, float b) { return a + (b - a) * next(); }
    int pick(int n) { return std::min(n - 1, int(next() * n)); }
};

inline constexpr float BEYOND = 540;    // the background goes on behind the last object, the end of the level is still on screen
inline constexpr float MAX_W = 180;     // very wide objects pop in and out at the screen edge

// Draws into the level. floor and ceiling follow the gameplay.
struct Pen {
    std::function<void(Out)> add;
    std::function<float(float)> floor, ceiling;
    std::function<int(float)> part = [](float) { return 0; };       // which section of the plan it is there
    std::function<bool(float, float)> solid = [](float, float) { return false; };       // whether a block or slope is there
    float length = 0;
    Rng rng {0};
    // Moves something that hangs free up or down until no block cuts through it. False if there is no room.
    bool room(float x, float& y, float r) const {
        for (float d : {0.f, 30.f, -30.f, 60.f, -60.f, 90.f, -90.f}) {
            bool ok = !solid(x, y + d);
            for (int i = 0; i < 8 && ok; i++) ok = !solid(x + std::cos(i * .7854f) * r, y + d + std::sin(i * .7854f) * r);
            if (ok && y + d - r > floor(x) - 1) { y += d; return true; }
        }
        return false;
    }

    void put(int id, float x, float y, float rot, float sx, float sy, int slot, int detail, int z, int zo) const { add({id, x, y, rot, sx, sy, slot, detail, z, zo, ""}); }
    void rect(float x, float y, float w, float h, int slot, int z, int zo, float rot = 0) const { put(916, x, y, rot, w / 15, h / 15, slot, slot, z, zo); }
    void disc(float x, float y, float d, int slot, int z, int zo) const { put(497, x, y, 0, d / 50, d / 50, slot, slot, z, zo); }
    // Solid at the bottom, fades out upwards. down turns it around.
    void fade(float x, float bottom, float w, float h, int slot, int z, int zo, bool down = false) const { put(1011, x, bottom + h / 2, down ? 180.f : 0.f, w / 30, h / 30, slot, slot, z, zo); }
    struct P { float x, y; };
    // Any triangle, from two right-angled ones that meet at its height.
    void triangle(P a, P b, P c, int slot, int z, int zo) const {
        auto len = [](P p, P q) { return std::hypot(q.x - p.x, q.y - p.y); };
        for (int i = 0; i < 2 && (len(a, b) < len(b, c) || len(a, b) < len(c, a)); i++) { P t = a; a = b; b = c; c = t; }     // the longest side is the base
        float l = len(a, b);
        if (l < .3f) return;
        P e {(b.x - a.x) / l, (b.y - a.y) / l}, n {-e.y, e.x};
        float h = (c.x - a.x) * n.x + (c.y - a.y) * n.y, f = (c.x - a.x) * e.x + (c.y - a.y) * e.y;
        if (h < 0) { triangle(b, a, c, slot, z, zo); return; }
        if (h < .3f) return;
        float rot = -std::atan2(e.y, e.x) * 180 / 3.14159265f;
        auto at = [&](float u, float v) { return P{a.x + e.x * u + n.x * v, a.y + e.y * u + n.y * v}; };
        float lap = l - f > .3f && slot != Shade ? .3f : 0;     // no seam between the two
        if (f > .3f) { auto m = at((f + lap) / 2, h / 2); put(693, m.x, m.y, rot, (f + lap) / 30, h / 30, slot, slot, z, zo); }
        if (l - f > .3f) { auto m = at((f + l) / 2, h / 2); put(693, m.x, m.y, rot + 90, h / 30, (l - f) / 30, slot, slot, z, zo); }
    }
    // Upright triangle whose left half lies in the light and the right one in the shade.
    void peak(float x, float base, float w, float h, int lit, int dark, int z, int zo, bool down = false) const {
        float y = base + (down ? -h : h) / 2;
        if (down) { put(693, x - w / 4, y, 270, h / 30, w / 60, lit, lit, z, zo); put(693, x + w / 4, y, 180, w / 60, h / 30, dark, dark, z, zo); }
        else { put(693, x - w / 4, y, 0, w / 60, h / 30, lit, lit, z, zo); put(693, x + w / 4, y, 90, h / 30, w / 60, dark, dark, z, zo); }
    }
};

// A straight surface: its middle, the direction along it, the length and how thick the block below is.
// The open air is to the left of the direction.
struct Surface { float x, y, ux, uy, len, thick; };
void drawCap(Pen& pen, Plan const& plan, Surface const& s);     // material on top of the blocks
void drawTrim(Pen& pen, Plan const& plan, Surface const& s);    // what belongs to it on their underside
// A whole block. open: sides that face the air, 1 north, 2 east, 4 south, 8 west.
struct WorkTile { float x, y; int open; size_t structure; };
void drawWorks(Pen& pen, Kit kit, std::vector<WorkTile> const& tiles);
void drawHall(Pen& pen, Kit kit, int thrift);
// The same after a single famous level, with another design in every section.
inline bool isReplica(Kit kit) { return kit >= Kit::Bloodbath; }
inline bool ownBlocks(Kit kit) { return kit >= Kit::Gothic; }      // every kit but Foundry has a file full of designs of its own
void drawReplica(Pen& pen, Kit kit, std::vector<WorkTile> const& tiles);
void drawReplicaScene(Pen& pen, Kit kit, int thrift);
// Orbs, pads and portals keep their look and get a setting. up and down: the free way to the next block.
void drawFixture(Pen& pen, Plan const& plan, LayoutObject const& o, float up, float down);
struct SpikeSpot { float x, y, w, h, rot; };
SpikeForm spikeForm(Plan const& plan);
void drawSpike(Pen& pen, Plan const& plan, SpikeSpot const& s);
void drawSpikeRow(Pen& pen, Plan const& plan, std::vector<SpikeSpot> const& row);     // side by side, from left to right as seen from the spikes
void drawScene(Pen& pen, Plan const& plan, Backdrop scene);
bool drawVista(Pen& pen, Backdrop scene);       // those that belong to a single style, false if it is none of them
bool drawBuildings(Pen& pen, Backdrop scene);
bool drawFace(Pen& pen, Pattern pattern, WorkTile const& t, float s = 1);       // the same for blocks
// Composed by hand, see Craft.cpp. open: sides that face the air, 1 north, 2 east, 4 south, 8 west.
struct CraftBox { float x, y, w, h; int open; float lid = 0; };      // lid: what the material on top covers
void drawCraftBox(Pen& pen, Craft craft, CraftBox const& box, int thrift);
void drawCraftEdge(Pen& pen, Craft craft, Surface const& s, bool covered, int thrift);     // covered: a material lies on its top sides
void drawCraftWedge(Pen& pen, Craft craft, Pen::P a, Pen::P b, Pen::P c);
void drawCraftSpikes(Pen& pen, Craft craft, std::vector<SpikeSpot> const& row, int thrift);
void drawCraftScene(Pen& pen, Craft craft, int thrift);
void drawCraftLand(Pen& pen, Craft craft, int layer, int thrift);      // ground behind the level, 0 far away, 1 close
void drawCraftFront(Pen& pen, Craft craft, std::function<float(float, float, bool)> const& room, int thrift);
struct BuildSite { float len, deep; bool stands, up; };     // stands: there is something solid at the other end
void drawBuildBox(Pen& pen, Build build, CraftBox const& box, int thrift);
void drawBuildSide(Pen& pen, Build build, Surface const& s, bool slope, bool first, bool last, float line, int thrift);       // first, last: a corner sticks out at that end
void drawBuildGrowth(Pen& pen, Build build, float x, float y, BuildSite const& site, int thrift);      // from the middle of a platform's free side
void drawPattern(Pen& pen, Backdrop scene);     // the regular, built ones among them

} // namespace deco
