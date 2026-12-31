// Real depth. What lies behind the gameplay moves with the camera, the further away the more, and the sides between two
// depths are gradient triggers whose four corners are objects of their own. That gives true perspective while playing:
// every edge runs towards one vanishing point, and the sides of a block open and close as the player passes it.
#pragma once
#include "Pen.hpp"
#include <map>
#include <string>
#include <vector>

namespace deco {

enum Depth { FRONT, TOOTH, BLOCK, LANE, CLOSE, MIDDLE, DISTANT, PEAKS, STARS, FORE, DEPTHS };
// How large something looks there compared to the gameplay.
inline constexpr float SCALE[DEPTHS] {1, .8f, .64f, .46f, .5f, .41f, .33f, .2f, .08f, 1.3f};

struct Corner { float x, y; Depth depth = FRONT; };
enum class Sight { Always, Before, After };     // whether a side is only there until the player has passed it, or from then on

struct Stage {
    Camera const& cam;
    std::vector<int> groups;        // free ones, every corner needs one
    float length;
    size_t next = 0;
    Stage(Camera const& c, std::vector<int> g, float l) : cam(c), groups(std::move(g)), length(l) {}

    // The point all lines run to: a little above the middle of the screen, so that the tops of the blocks are seen.
    static constexpr float RAISE = 72, HALF = 285, AHEAD = 75;
    float eye(float x) const { return cam.at(cam.view, x - AHEAD) + 160 + RAISE; }
    // The place in the level that is on screen at (u,v) while the middle of the screen is at x. u from the middle, v from the lower edge.
    Corner place(float x, float u, float v, Depth d) const { return {x + u / SCALE[d], eye(x) + (v - 160 - RAISE) / SCALE[d], d}; }

    size_t left() const { return groups.size() - next; }
    // Moves something to its depth: smaller, and to where it is seen when the camera is close to it.
    void put(Out o, Depth d);
    // Seen from the front: a0 and b0 are the near corners, a1 and b1 the ones behind them. from is the colour in front.
    // layer: 6 right behind the blocks, 5 and 4 behind that, 12 in front of everything. order: -5..0
    bool side(Corner a0, Corner b0, Corner a1, Corner b1, int from, int to, int layer, int order, Sight sight = Sight::Always, std::string const& carry = "");
    std::vector<Out> finish();

private:
    struct Face { int corner[4]; int from, to, layer, order; float start, end; };
    std::vector<Face> faces;
    std::vector<Out> things;
    std::map<std::pair<int, int>, int> movers;              // depth and stretch of the level
    std::map<std::string, int> corners;
    static float stretch(Depth d) { return d >= PEAKS ? 1500.f : 480.f; }
    int mover(Depth d, float x);
    int corner(Corner c, std::string const& carry);
    Corner shown(Corner c) const;
};

struct Rim { Pen::P a, b; float nx, ny, thick; bool endA, endB; std::string carry; };   // an open side of a block, a to b. end: an outer corner
void drawDepth(Stage& stage, Pen& pen, Plan const& plan, std::vector<Rim> rims, std::vector<SpikeSpot> const& spikes, std::function<bool(float)> const& ground);

} // namespace deco
