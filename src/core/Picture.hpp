#pragma once
// Rebuilds pictures out of soft dots: every dot is moved, stretched, turned and coloured until all of them together look like the picture.
// Several pictures make an animation. What stays the same in all of them is only there once.
#include "Deco.hpp"
#include <functional>
#include <span>

namespace deco {

struct Picture { int w = 0, h = 0; std::vector<uint8_t> rgba; };     // not premultiplied
Picture shrink(Picture const& picture, int side);                   // a copy that is at most that wide and high
constexpr int OPACITIES = 5;                                        // an object is 1/5, 2/5 ... 5/5 opaque, every step needs a colour channel

// One object: its middle and the two half axes, in pixels of the first picture, y down.
struct Shape {
    float x = 0, y = 0, ax = 0, ay = 0, bx = 0, by = 0; RGB color;
    enum Kind : uint8_t { Blob, Plate, Square } kind = Blob;        // fades out from the middle on, only at its rim, or not at all (the block behind the others)
    uint8_t opacity = OPACITIES;
    int16_t frame = -1;             // -1: in every picture
};
struct Mosaic {
    int w = 0, h = 0, frames = 1;   // size the shapes refer to
    std::vector<Shape> shapes;      // in the order they are drawn, first those of every picture
};

// A spot that matters more than the rest. x, y and size are parts of the picture, 0..1.
struct Focus { float x = .5f, y = .5f, size = .08f; };
// maxObjects is for all pictures together. They get the shape of the first one. progress gets 0..1 and returns false to stop, then the result is empty.
Mosaic buildMosaic(std::span<Picture const> pictures, size_t maxObjects, std::vector<Focus> const& focus = {}, std::function<bool(float)> const& progress = {});
// What it will look like.
Picture drawMosaic(Mosaic const& mosaic, int width, int frame = 0);

// How an animation runs: shown one after the other, by groups that are switched on and off.
struct Motion {
    std::vector<int> groups;        // two free ones per picture
    float seconds = .2f;            // per picture
    bool loop = true;
};
size_t triggerCount(int frames);    // at most
// As objects, height units tall with the middle at x, y. channels hold pure red from 1/5 to 5/5 opaque, every object turns it into its own colour.
// It takes up to three Z layers from layer on. marker is the second editor layer. Triggers left of x = 0 have to stay there.
std::string mosaicString(Mosaic const& mosaic, float x, float y, float height, std::array<int, OPACITIES> const& channels, int layer, int marker, Motion const& motion = {});

} // namespace deco
