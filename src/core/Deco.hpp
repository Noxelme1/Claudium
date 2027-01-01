#pragma once
// Deco engine. No Geode/cocos in here so it can be tested without the game.
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace deco {

struct RGB { int r = 255, g = 255, b = 255; };

// Every slot gets its own colour channel in the level.
enum Slot { Fill, Texture, Edge, Glow, Shade, Main, Detail, Accent, Far, Near, Light, Frame, CapTop, CapDark, Haze, SLOT_COUNT };
inline constexpr std::array<char const*, SLOT_COUNT> SLOT_NAMES {
    "fill", "texture", "edge", "glow", "shade", "main", "detail", "accent", "far", "near", "light", "frame", "cap", "cap_dark", "haze"
};

// One more channel, the same in every style: a pure red that orbs and portals turn to their own hue.
inline constexpr int SIGNAL = SLOT_COUNT, CHANNEL_COUNT = SLOT_COUNT + 1;

struct Palette {
    RGB bg, ground;
    std::array<RGB, SLOT_COUNT> slots;
};

struct Section { float at = 0; Palette colors; };   // at = 0..100 % of the level

enum class Anchor { Floor, Ceiling, Wall, Hazard, Inside, Background, Sky };
inline constexpr std::array<char const*, 7> ANCHOR_NAMES {
    "floor", "ceiling", "wall", "hazard", "inside", "background", "sky"
};

struct Part {
    std::string object;
    float x = 0, y = 0, rot = 0, sx = 1, sy = 1;
    Slot color = Main, detail = Detail;
};

struct Module {
    std::string name;
    Anchor anchor = Anchor::Floor;
    float spacing = 90;     // average distance between two copies, in units (30 = one block)
    float jitter = 0.15f;   // random size difference, 0..0.5
    bool front = false;     // in front of the player instead of behind
    std::vector<Part> parts;
};

inline constexpr std::array<char const*, 8> TEXTURE_NAMES {
    "none", "cobblestone", "bricks", "cracked", "planks", "craters", "marble", "waves"
};
inline constexpr std::array<char const*, 6> EDGE_NAMES { "line", "double", "segmented", "soft", "bold", "bolts" };
// What is drawn inside the blocks. Every structure picks one from the plan's list.
enum class Pattern { Plain, Nodes, Truss, Panels, Tiles, Marks, Frames, Hatch, Ribs, Maze, Facets, Glass, Planks, Strata, Checker, Dots, Scales,
    Chain, Lattice, Holes, Cells, Crest, Circuit, Mesh, Stripes, Bricks, Rock, Bevel, Panel, Crust, Moons, GlassBrick, Weave, Pins, Glyphs };
inline constexpr std::array<char const*, 35> PATTERN_NAMES { "plain", "nodes", "truss", "panels", "tiles", "marks", "frames", "hatch", "ribs", "maze", "facets", "glass", "planks", "strata", "checker", "dots", "scales",
    "chain", "lattice", "holes", "cells", "crest", "circuit", "mesh", "stripes", "bricks", "rock", "bevel", "panel", "crust", "moons", "glass_bricks", "weave", "pins", "glyphs" };
inline constexpr std::array<char const*, 5> SPIKE_NAMES { "original", "nested", "dark", "solid", "fang" };
// A second line that follows the outline deeper inside. Thorns point outwards instead.
enum class Contour { None, Wire, Bricks, Zigzag, Dashes, Thorns };
inline constexpr std::array<char const*, 6> CONTOUR_NAMES { "none", "wire", "bricks", "zigzag", "dashes", "thorns" };
// Blocks as architecture instead of a pattern: girders, posts, rooms. Gives the style its furniture.
enum class Kit { None, Foundry, Gothic, Tech, Bloodbath, Tartarus, SonicWave };
inline constexpr std::array<char const*, 7> KIT_NAMES { "none", "foundry", "gothic", "tech", "bloodbath", "tartarus", "sonicwave" };
// The shape of the spikes, every style has its own. Auto takes one that suits the material.
enum class SpikeForm { Auto, Thorn, Claw, Shard, Lance, Drill, Flame, Rock, Holo, Split, Blade, Steps, Cone, Frame, Sting, Tiles, Burst, Fin, Blood, Circles, Sonic, Tartar, Dead, Dream, Wind, Dash, Grate, Window, Stake, Harpoon, Peak, Coil, Halftone, Spire, Ringed, Shell, Bamboo, Obelisk, Trace, Duo, Dripstone, Trident, Eclipse, Tower, Nested, Facets, Lotus, Wheat, Tentacle, Flask, Rose, Bolt, Slats, Prism, Kite };
inline constexpr std::array<char const*, 55> SPIKE_FORM_NAMES { "auto", "thorn", "claw", "shard", "lance", "drill", "flame", "rock", "holo", "split", "blade", "steps", "cone", "frame", "sting", "tiles", "burst", "fin", "blood", "circles", "sonic", "tartar", "dead", "dream", "wind", "dash", "grate", "window", "stake", "harpoon", "peak", "coil", "halftone", "spire", "ringed", "shell", "bamboo", "obelisk", "trace", "duo", "dripstone", "trident", "eclipse", "tower", "nested", "facets", "lotus", "wheat", "tentacle", "flask", "rose", "bolt", "slats", "prism", "kite" };
// What is built around a portal.
enum class Gate { Auto, Machine, Arch, Crystal, Wreath, Rune, Bracket, Neon, Maw, Blocks, Orbit, Stripes, Cells, Rays, Cog, Blood, Zigzag, Hexagon, Beams, Spokes, Notched, Dashes, Press, Rosette, Posts, Helm, Frost, Arc, Boom, Gable, Saturn, Panes, Shell, Fronds, Splash, Chip, Shuriken, Halves, Geode, Vent, Pylon, Corona, Sign, Draft, Nested, Facets, Moon, Roses, Bolts, Sun, Canyon, Tank, Tentacles, Tunnel, Octagram };
inline constexpr std::array<char const*, 55> GATE_NAMES { "auto", "machine", "arch", "crystal", "wreath", "rune", "bracket", "neon", "maw", "blocks", "orbit", "stripes", "cells", "rays", "cog", "blood", "zigzag", "hexagon", "beams", "spokes", "notched", "dashes", "press", "rosette", "posts", "helm", "frost", "arc", "boom", "gable", "saturn", "panes", "shell", "fronds", "splash", "chip", "shuriken", "halves", "geode", "vent", "pylon", "corona", "sign", "draft", "nested", "facets", "moon", "roses", "bolts", "sun", "canyon", "tank", "tentacles", "tunnel", "octagram" };
enum class Silhouette { None, Thorns, Rocks, Spikes, Leaves };
inline constexpr std::array<char const*, 5> SILHOUETTE_NAMES { "none", "thorns", "rocks", "spikes", "leaves" };
enum class Backdrop { Grid, Blocks, Triangles, Rays, Echo, City, Bricks, Columns, Shards, Hexes, Peaks, Pines, Arches, Clouds, Islands, Factory, Aurora, Cavern, Rings, Stripes, Sea, Dots,
    Gears, Notes, Diagonals, Pyramids, Battlements, Masonry, Streaks, Waves, Thornrows, Diamonds, Garlands, Pillars, Hall, Orrery, Greenhouse, Cubes, Board, Ruins, Clocktower, Lab, Nuclear, Idols, Spires };
inline constexpr std::array<char const*, 45> BACKDROP_NAMES { "grid", "blocks", "triangles", "rays", "echo", "city", "bricks", "columns", "shards", "hexes",
    "peaks", "pines", "arches", "clouds", "islands", "factory", "aurora", "cavern", "rings", "stripes", "sea", "dots",
    "gears", "notes", "diagonals", "pyramids", "battlements", "masonry", "streaks", "waves", "thornrows", "diamonds", "garlands", "pillars", "hall", "orrery", "greenhouse", "cubes", "board", "ruins", "clocktower", "lab", "nuclear", "idols", "spires" };
// The material that lies on top of the blocks. Its colours are the slots cap and cap_dark.
enum class Cap { None, Grass, Snow, Drip, Plate, Planks, Bricks, Neon, Leaves, Blocky };
inline constexpr std::array<char const*, 10> CAP_NAMES { "none", "grass", "snow", "drip", "plate", "planks", "bricks", "neon", "leaves", "blocky" };

// What holds floating blocks: columns or trusses down to the floor, chains up to the ceiling.
enum class Support { None, Pillars, Truss, Chains };
inline constexpr std::array<char const*, 4> SUPPORT_NAMES { "none", "pillars", "truss", "chains" };

// Styles with a picture, a drawing for the blocks and shapes in front that are made for them alone, see Craft.cpp.
enum class Craft { None, Tide, Abyss, Cave, Dragon, Jungle, Eclipse, Lava, Ice, Storm, Relic, Space, City, Diorama, Furnace, Circuit, Gem, Midnight, Flat };

// Structuring instead of decoration: plain blocks only, see Structure.cpp.
enum class Build { None, Blocks, Pillars, Steps, Slopes, Outline, Arches, Bricks, Chains, Saws, Mixed };

struct Plan {
    std::string title, summary;
    int texture = 0;
    float textureOpacity = 0.35f;
    int edge = 0;
    float edgeWidth = 2.5f;
    float glow = 0.5f;          // 0..1
    float halo = 22;            // how far the glow around the blocks reaches
    float extrude = 0;          // an open 3D frame behind the blocks of this depth, 0..14
    Kit kit = Kit::None;
    int thrift = 0;             // set by the engine when the object limit is reached: 1 to 3 leave out more and more
    bool solidSide = false;     // the frame is filled
    bool depth = false;         // real perspective while playing, see Stage.hpp
    Craft craft = Craft::None;
    Build build = Build::None;
    Contour contour = Contour::None;
    bool orderly = false;       // everything sits on a regular, mirrored grid instead of being scattered
    float pulseBpm = 0;         // 0 = no pulse
    float pulseStart = 0;       // seconds until the first beat
    bool motion = false;        // what hangs in the air floats up and down
    bool background = true;
    bool fixtures = true;       // settings around orbs, pads and portals, otherwise they only get some light
    std::vector<Pattern> patterns {Pattern::Plain};
    int spikes = 1;
    SpikeForm spikeForm = SpikeForm::Auto;
    Gate gate = Gate::Auto;
    Silhouette frame = Silhouette::None;    // dark shapes at the top and bottom of the screen
    std::vector<Backdrop> backdrop;
    Support support = Support::None;
    Cap cap = Cap::None;
    bool cycleAtPortals = false;            // change to the next section's colours at every game mode change
    std::vector<Section> sections;
    std::vector<Module> modules;
};

struct CatalogEntry { char const* name; int id; float w, h; float k; char const* note; };
std::vector<CatalogEntry> const& catalog();
CatalogEntry const* findObject(std::string const& name);

// ---- input ----
// Filler: looks like a block but has no hitbox. Decor: any other visible decoration.
enum class Kind { Solid, Slope, Hazard, Interactive, Speed, Other, Filler, Decor };
// x, y, w, h is the hitbox. px, py, rot, scale and flipY describe the sprite.
struct LayoutObject {
    Kind kind = Kind::Other; int id = 0; float x = 0, y = 0, w = 30, h = 30;
    float px = 0, py = 0, rot = 0, scale = 1; bool flipY = false, flipX = false;
    float scaleX = 0;           // 0: like scale
    float ow = 0, oh = 0;       // size of the hitbox before it was turned
    bool warped = false;        // turned differently in x and y
    bool ramp = false;          // a slope without a hitbox (only as Filler)
    float light = 1;            // brightness of its colour, 0..1
    int layer = 0;              // z layer it is drawn on
    std::string groups;         // "1.2", what is drawn over it moves along
};
// What the screen shows, one value per 30 units.
struct Camera {
    std::vector<float> path;            // height of the player
    std::vector<float> view;            // lower edge of the screen while the player is there
    std::vector<float> bottom;          // lower edge of the screen, averaged over the time a place is visible
    std::vector<float> low, high;       // all that is ever on screen there
    std::vector<float> roof, floor;     // the player surely never walks on top of blocks higher than roof, or under blocks lower than floor
    float shift = 0;                    // of a part that was cut out of the level
    size_t known = 0;                   // columns that come from a playtest
    float at(std::vector<float> const& v, float x) const {
        if (v.empty()) return 0;
        float p = (x + shift) / 30 - .5f; int last = int(v.size()) - 1, i = int(p < 0 ? 0 : p > last ? last : p);
        float f = p - i; f = f < 0 ? 0 : f > 1 ? 1 : f;
        return v[i] + (v[i < last ? i + 1 : last] - v[i]) * f;
    }
};
struct Layout {
    std::vector<LayoutObject> objects;
    int startSpeed = 0;         // GD "kA4": 0 normal, 1 slow, 2 fast, 3 faster, 4 fastest
    float startRoom = 0;        // height the camera is locked to at the start, 0: it follows the player
    struct Spot { float x, y; };
    Camera camera;              // empty: findCamera works it out
    std::vector<Spot> trail;    // where the player was in the last playtest
    float length() const;
};

Camera findCamera(Layout const& layout);

// ---- output ----
inline constexpr int OWN_CHANNEL = 100000;
constexpr int NEW_BLOCK = -5;           // z order of the blocks a structure adds to the layout, everything else in it is only the picture
struct Out {
    int id = 0;
    float x = 0, y = 0, rot = 0, sx = 1, sy = 1;
    int slot = -1, detail = -1;   // -1 = no colour (triggers), from OWN_CHANNEL on a channel of the game itself
    int z = 1, zo = 0;
    std::string extra;            // raw key,value pairs
    int group = 0;                // 1.. = one of the plan's own groups
    std::string carry;            // groups of the layout object it belongs to
};
// A copy of a layout object in the plan's colours.
struct Paint { size_t index; int main, detail, z, zo; };    // z 0: stays on its layer
struct Result {
    std::vector<Out> objects;
    std::vector<Paint> painted;
    std::vector<size_t> covered;  // layout objects that are fully drawn over
    bool truncated = false;
};

// Channel opacity/blending for a slot, derived from the plan.
float slotOpacity(Plan const&, int slot);
inline RGB slotColor(Palette const& p, int slot) { return slot == SIGNAL ? RGB{255, 60, 60} : p.slots[slot]; }
bool slotBlending(int slot);

inline constexpr int GROUP_COUNT = 2;
Result buildStructure(Layout const&, Plan const&, uint32_t seed, size_t maxObjects);     // what decorate does for a plan with build
Result decorate(Layout const&, Plan const&, uint32_t seed, size_t maxObjects, int firstChannel, int firstGroup = 1, std::vector<int> const& groups = {});     // groups: free ones, only styles with real depth need them
std::string toLevelString(std::vector<Out> const&, int firstChannel, int marker, int firstGroup = 1);

struct Beat { float bpm = 0, start = 0, clarity = 0; };   // clarity below 3: rather a guess
Beat findBeat(std::vector<float> const& mono, float rate);

// ---- built-in themes (the styles to pick from, also examples for Claude) ----
std::vector<std::string> presetNames();
enum class Category { Detailed, Famous, Nature, Places, Fantasy, Glow, Modern, Experimental, Classic, Structure };
inline constexpr std::array<char const*, 10> CATEGORY_NAMES { "Detailed", "Famous", "Nature", "Places", "Fantasy", "Glow", "Modern", "3D", "Classic", "Structure" };
Category presetCategory(std::string const& name);
Plan preset(std::string const& name, size_t theme = 0);

// Colour themes, usable with every style. The first one keeps the style's own colours.
struct Tone { float hue = 0, sat = 0; };
struct Theme { char const* name; Tone base, glow, accent; RGB swatch(int role) const; };
std::vector<Theme> const& themes();

// The colours a creator can set themselves.
inline constexpr std::array<char const*, 5> OWN_COLORS { "Background", "Blocks", "Outline", "Accent", "Glow" };
RGB& ownColor(Palette& colors, int role);
void setOwnColor(Plan& plan, int role, RGB color);

} // namespace deco
