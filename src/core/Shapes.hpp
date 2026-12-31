#pragma once
// Geometry shared by all blocks of a level: what belongs together, and which part of a side is really exposed.
#include "Deco.hpp"
#include <cmath>
#include <string>
#include <unordered_map>
#include <vector>

namespace deco {

struct Point { float x = 0, y = 0; };
inline Point turn(Point p, float degrees) {     // clockwise, like the game
    float a = degrees * 3.14159265f / 180, c = std::cos(a), s = std::sin(a);
    return {p.x * c + p.y * s, -p.x * s + p.y * c};
}

// A convex piece of a structure in level coordinates.
struct Poly {
    std::vector<Point> p;       // counter-clockwise
    int group = 0;
    std::string carry;          // object groups. What moves on its own is not merged with the rest.
    float l = 0, r = 0, b = 0, t = 0;
};

class Shapes {
    std::vector<Poly> m_all;
    std::unordered_map<int, std::vector<int>> m_columns;
    static constexpr float WIDTH = 120;

    template <class F> void around(float l, float r, F&& f) const;
public:
    void add(Poly poly);
    std::vector<Poly> const& all() const { return m_all; }
    // Is the point inside of a piece of another group? With below only groups with a smaller number count.
    bool inside(Point p, int group, std::string const& carry, bool below = false) const;
    // The parts of a line (0..1) that no other group covers.
    std::vector<std::pair<float, float>> exposed(Point a, Point b, int group, std::string const& carry) const;
};

// A thin line of the layout that nothing could be filled next to.
struct Wall { Point a, b; float thick; Point inward; std::string carry; };

// Turns outline pieces into shapes that can be drawn: lines that face each other enclose a solid area,
// fillers next to blocks are part of them. The first objects keep their index, new ones are added at the end.
struct Prepared { Layout layout; std::vector<Wall> walls; std::vector<size_t> lines; };
Prepared prepare(Layout const& in);

} // namespace deco
