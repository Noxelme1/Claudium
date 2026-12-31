#include "Claude.hpp"
#include <Geode/Geode.hpp>
#include <algorithm>
#include <cstdlib>

using namespace geode::prelude;
using matjson::Value;

namespace {

Value obj(std::initializer_list<std::pair<char const*, Value>> items) {
    auto v = Value::object();
    for (auto& [k, x] : items) v.set(k, x);
    return v;
}
template <class List, class F>
Value list(List const& items, F&& f) {
    auto v = Value::array();
    for (auto& i : items) v.push(f(i));
    return v;
}
Value text(char const* s) { return Value(std::string(s)); }

// ---- plan <-> json ----
Value colorsJson(deco::Palette const& p) {
    auto hex = [](deco::RGB c) { return Value(fmt::format("#{:02x}{:02x}{:02x}", c.r, c.g, c.b)); };
    auto v = obj({{"bg", hex(p.bg)}, {"ground", hex(p.ground)}});
    for (int i = 0; i < deco::SLOT_COUNT; i++) v.set(deco::SLOT_NAMES[i], hex(p.slots[i]));
    return v;
}
Value planJson(deco::Plan const& p) {
    auto num = [](float f) { return Value(std::round(f * 1000.0) / 1000.0); };
    return obj({
        {"title", Value(p.title)}, {"summary", Value(p.summary)},
        {"texture", text(deco::TEXTURE_NAMES[p.texture])}, {"texture_opacity", num(p.textureOpacity)},
        {"edge", text(deco::EDGE_NAMES[p.edge])}, {"edge_width", num(p.edgeWidth)},
        {"patterns", list(p.patterns, [](auto x) { return text(deco::PATTERN_NAMES[int(x)]); })},
        {"contour", text(deco::CONTOUR_NAMES[int(p.contour)])}, {"depth", num(p.extrude)}, {"depth_filled", Value(p.solidSide)}, {"orderly", Value(p.orderly)}, {"kit", text(deco::KIT_NAMES[int(p.kit)])},
        {"spikes", text(deco::SPIKE_NAMES[p.spikes])}, {"spike_form", text(deco::SPIKE_FORM_NAMES[int(p.spikeForm)])}, {"gate", text(deco::GATE_NAMES[int(p.gate)])}, {"silhouette", text(deco::SILHOUETTE_NAMES[int(p.frame)])},
        {"backdrop", list(p.backdrop, [](auto x) { return text(deco::BACKDROP_NAMES[int(x)]); })},
        {"support", text(deco::SUPPORT_NAMES[int(p.support)])}, {"cap", text(deco::CAP_NAMES[int(p.cap)])},
        {"glow", num(p.glow)}, {"pulse_bpm", num(p.pulseBpm)},
        {"sections", list(p.sections, [&](auto& s) { return obj({{"at", num(s.at)}, {"colors", colorsJson(s.colors)}}); })},
        {"modules", list(p.modules, [&](auto& m) { return obj({
            {"name", Value(m.name)}, {"anchor", text(deco::ANCHOR_NAMES[int(m.anchor)])},
            {"spacing", num(m.spacing)}, {"jitter", num(m.jitter)}, {"front", Value(m.front)},
            {"parts", list(m.parts, [&](auto& x) { return obj({
                {"object", Value(x.object)}, {"x", num(x.x)}, {"y", num(x.y)}, {"rot", num(x.rot)},
                {"sx", num(x.sx)}, {"sy", num(x.sy)},
                {"color", text(deco::SLOT_NAMES[x.color])}, {"detail", text(deco::SLOT_NAMES[x.detail])}
            }); })}
        }); })}
    });
}

template <class Names>
int indexOf(Names const& names, std::string const& s, int fallback) {
    for (size_t i = 0; i < names.size(); i++) if (s == names[i]) return int(i);
    return fallback;
}
float number(Value const& v, char const* k, float def, float lo, float hi) {
    float f = float(v[k].asDouble().unwrapOr(def));
    return std::isfinite(f) ? std::clamp(f, lo, hi) : def;
}
std::string str(Value const& v, char const* k) { return v[k].asString().unwrapOr(""); }

deco::RGB readColor(Value const& v, char const* k) {
    auto s = str(v, k);
    if (s.size() == 7 && s[0] == '#') {
        char* end = nullptr;
        long n = std::strtol(s.c_str() + 1, &end, 16);
        if (end && !*end) return {int(n >> 16 & 255), int(n >> 8 & 255), int(n & 255)};
    }
    return {};
}

// The numbers come from a model, so everything is clamped to something the game can handle.
Result<deco::Plan> readPlan(Value const& v) {
    deco::Plan p;
    p.title = str(v, "title");
    p.summary = str(v, "summary");
    p.texture = indexOf(deco::TEXTURE_NAMES, str(v, "texture"), 0);
    p.textureOpacity = number(v, "texture_opacity", .35f, 0, 1);
    p.edge = indexOf(deco::EDGE_NAMES, str(v, "edge"), 0);
    p.edgeWidth = number(v, "edge_width", 2.5f, 1, 6);
    p.glow = number(v, "glow", .5f, 0, 1);
    p.patterns.clear();
    for (auto& x : v["patterns"]) if (p.patterns.size() < 4) p.patterns.push_back(deco::Pattern(indexOf(deco::PATTERN_NAMES, x.asString().unwrapOr(""), 0)));
    if (p.patterns.empty()) p.patterns.push_back(deco::Pattern::Plain);
    p.contour = deco::Contour(indexOf(deco::CONTOUR_NAMES, str(v, "contour"), 0));
    p.extrude = number(v, "depth", 0, 0, 14);
    p.solidSide = v["depth_filled"].asBool().unwrapOr(false);
    p.kit = deco::Kit(indexOf(deco::KIT_NAMES, str(v, "kit"), 0));
    p.orderly = v["orderly"].asBool().unwrapOr(false);
    p.spikes = indexOf(deco::SPIKE_NAMES, str(v, "spikes"), 1);
    p.spikeForm = deco::SpikeForm(indexOf(deco::SPIKE_FORM_NAMES, str(v, "spike_form"), 0));
    p.gate = deco::Gate(indexOf(deco::GATE_NAMES, str(v, "gate"), 0));
    p.frame = deco::Silhouette(indexOf(deco::SILHOUETTE_NAMES, str(v, "silhouette"), 0));
    for (auto& x : v["backdrop"]) {
        int i = indexOf(deco::BACKDROP_NAMES, x.asString().unwrapOr(""), -1);
        if (i >= 0 && std::find(p.backdrop.begin(), p.backdrop.end(), deco::Backdrop(i)) == p.backdrop.end()) p.backdrop.push_back(deco::Backdrop(i));
    }
    p.support = deco::Support(indexOf(deco::SUPPORT_NAMES, str(v, "support"), 0));
    p.cap = deco::Cap(indexOf(deco::CAP_NAMES, str(v, "cap"), 0));
    if (p.kit != deco::Kit::None) p.cap = deco::Cap::None;
    p.pulseBpm = number(v, "pulse_bpm", 0, 0, 400);
    for (auto& s : v["sections"]) {
        deco::Section x;
        x.at = number(s, "at", 0, 0, 100);
        x.colors.bg = readColor(s["colors"], "bg");
        x.colors.ground = readColor(s["colors"], "ground");
        for (int i = 0; i < deco::SLOT_COUNT; i++) x.colors.slots[i] = readColor(s["colors"], deco::SLOT_NAMES[i]);
        p.sections.push_back(x);
        if (p.sections.size() == 12) break;
    }
    if (p.sections.empty()) return Err("Claude sent no colors.");
    std::sort(p.sections.begin(), p.sections.end(), [](auto& a, auto& b) { return a.at < b.at; });
    p.sections[0].at = 0;
    for (auto& m : v["modules"]) {
        deco::Module x;
        x.name = str(m, "name");
        x.anchor = deco::Anchor(indexOf(deco::ANCHOR_NAMES, str(m, "anchor"), 0));
        x.spacing = number(m, "spacing", 100, 12, 3000);
        x.jitter = number(m, "jitter", .15f, 0, .5f);
        x.front = m["front"].asBool().unwrapOr(false);
        for (auto& q : m["parts"]) {
            deco::Part y;
            y.object = str(q, "object");
            if (!deco::findObject(y.object)) continue;
            y.x = number(q, "x", 0, -400, 400);
            y.y = number(q, "y", 0, -400, 400);
            y.rot = number(q, "rot", 0, -360, 360);
            y.sx = number(q, "sx", 1, .02f, 15);
            y.sy = number(q, "sy", 1, .02f, 15);
            y.color = deco::Slot(indexOf(deco::SLOT_NAMES, str(q, "color"), deco::Main));
            y.detail = deco::Slot(indexOf(deco::SLOT_NAMES, str(q, "detail"), deco::Detail));
            x.parts.push_back(y);
            if (x.parts.size() == 24) break;
        }
        if (!x.parts.empty()) p.modules.push_back(std::move(x));
        if (p.modules.size() == 20) break;
    }
    return Ok(std::move(p));
}

// ---- request ----
Value schema() {
    auto type = [](char const* t) { return obj({{"type", text(t)}}); };
    auto choice = [](auto const& names) { return obj({{"type", text("string")}, {"enum", list(names, [](auto n) { return Value(std::string(n)); })}}); };
    auto array = [](Value items) { return obj({{"type", text("array")}, {"items", std::move(items)}}); };
    auto object = [](Value props) {
        auto req = Value::array();
        for (auto& p : props) req.push(Value(p.getKey().value_or("")));
        return obj({{"type", text("object")}, {"properties", props}, {"required", req}, {"additionalProperties", Value(false)}});
    };
    std::vector<char const*> objects;
    for (auto& e : deco::catalog()) objects.push_back(e.name);

    auto colors = obj({{"bg", type("string")}, {"ground", type("string")}});
    for (auto s : deco::SLOT_NAMES) colors.set(s, type("string"));
    auto part = object(obj({
        {"object", choice(objects)}, {"x", type("number")}, {"y", type("number")}, {"rot", type("number")},
        {"sx", type("number")}, {"sy", type("number")}, {"color", choice(deco::SLOT_NAMES)}, {"detail", choice(deco::SLOT_NAMES)}
    }));
    auto module = object(obj({
        {"name", type("string")}, {"anchor", choice(deco::ANCHOR_NAMES)}, {"spacing", type("number")},
        {"jitter", type("number")}, {"front", type("boolean")}, {"parts", array(part)}
    }));
    return object(obj({
        {"title", type("string")}, {"summary", type("string")},
        {"texture", choice(deco::TEXTURE_NAMES)}, {"texture_opacity", type("number")},
        {"edge", choice(deco::EDGE_NAMES)}, {"edge_width", type("number")},
        {"patterns", array(choice(deco::PATTERN_NAMES))}, {"spikes", choice(deco::SPIKE_NAMES)}, {"spike_form", choice(deco::SPIKE_FORM_NAMES)}, {"gate", choice(deco::GATE_NAMES)},
        {"contour", choice(deco::CONTOUR_NAMES)}, {"depth", type("number")}, {"depth_filled", type("boolean")}, {"orderly", type("boolean")}, {"kit", choice(deco::KIT_NAMES)},
        {"silhouette", choice(deco::SILHOUETTE_NAMES)}, {"backdrop", array(choice(deco::BACKDROP_NAMES))},
        {"support", choice(deco::SUPPORT_NAMES)}, {"cap", choice(deco::CAP_NAMES)},
        {"glow", type("number")}, {"pulse_bpm", type("number")},
        {"sections", array(object(obj({{"at", type("number")}, {"colors", object(colors)}})))},
        {"modules", array(module)}
    }));
}

std::string systemPrompt() {
    std::string s = R"(You are an experienced Geometry Dash level decorator working inside the level editor. The creator has built the layout (the gameplay) and describes the look they want. You design the decoration as a plan; an engine places it in the level.

What the engine does with your plan
- It merges the layout blocks into clean structures and draws each one with a body (fill), a texture, light falling in from the surface (shade), an outline (edge) and an outer glow (glow).
- It copies your modules along the level. It keeps them away from spikes, orbs, pads and portals.
- It puts pools of the light colour into the background, plus the backdrops you choose.
- It redraws spikes, and it gives orbs, pads and portals mounts and light in their own colours.
- It works out where the player's camera is and places the background there.
- It switches colours at each section with colour triggers, and moves a switch to a game mode portal if one is close.
- It follows slopes, fills hollow outlines, centres or mirrors large modules on platforms and shrinks modules in narrow gaps.

Units and coordinates
- 30 units are one block, the player is one block big, the screen shows about 19 x 10 blocks.
- A module's origin is the point where it touches its surface. +y points away from the surface into the open air, for ceilings and walls as well, because the engine turns the module.
- x and y give the centre of a part. To stand an object on the surface use y = height * sy / 2. Object sizes are in the list below.
- sx and sy scale the object, rot is clockwise in degrees. Parts are drawn in list order, later ones on top.

Anchors
- floor, ceiling, wall: on block surfaces, floor also on the ground.
- inside: inside large solid blocks, for example gears, veins or panel lights. Keep these small.
- hazard: behind every spike or saw.
- background: far behind the gameplay, origin at the bottom of the screen. Use big silhouettes (scale 2 to 5) and cover their base with a wide rect so nothing floats.
- sky: scattered in the air behind the gameplay.

Colours
- fill, texture, edge, glow, shade, main, detail, accent, far, near, light, frame, cap, cap_dark and haze are colour slots. A part takes its colour from "color"; two-coloured objects also use "detail".
- glow and light are additive: use them for glow_orb and fade. far is semi-transparent, for the furthest background layer; near is for the layer in front of it. haze is the mist the distance fades into and the light on far summits and clouds. A haze in another hue than the edge gives the picture depth.
- All colours are written as #rrggbb.

Block design
- edge: line is one clean outline, double adds a thin inner line, segmented adds a divided band, soft is a dark outline without glow lines, bold is a dark outline with a bright one inside, bolts puts riveted plates on the corners.
- cap: the material on top of the blocks and of the ground, in the colours cap and cap_dark. grass, snow (also good for sand), drip (slime, honey, lava, icing), plate (metal), planks, bricks, neon, leaves, blocky (pixel look) or none. This gives a style its character, so choose one unless the look is flat and modern.
- patterns: what is drawn inside the blocks. Give one to three; every connected structure uses one of them, so neighbours differ.
  plain: only texture and light, the right choice with a texture. nodes: glowing joints along the rim. truss: a band of small triangles along the rim. panels: tech panels in fields. tiles: a grid of bevelled tiles. marks: a few small symbols on an almost empty dark face. frames: framed emblems in the corners with long narrow fields between them. hatch: fields of diagonal stripes. ribs: upright bars. maze: a network of thin bright lines. facets: folded low-poly triangles. glass: shiny panes. planks: wooden boards. strata: layers of rock or earth. checker: a chessboard. dots: a dot pattern. scales: dragon scales.
  Made of the game's own block parts, for the look of well-known levels: chain: a thick rail with crossbars along the rim (Nine Circles). lattice: a grid of rails (Sonic Wave). circuit: squares joined by lines. mesh: circles joined by diagonals (Windy Landscape). bricks: a brick wall in the colour texture. rock: split rock in the colour texture. bevel: bevelled squares. panel: metal frames with hazard stripes. crust: a jagged rim. crest: framed boxes on the corners. holes, cells, stripes: round holes, a plain bright grid, slanted bars. Made for one theme each: moons: the phases of the moon in rows. glass_bricks: thick shiny glass bricks. weave: bands woven over and under each other. pins: a circuit board with gold contacts along the rim. glyphs: stone slabs with carved signs, some of them glow.
- kit: none, or turn the blocks into architecture, the most detailed look: girders along the surfaces, lamp posts, light tubes and furnished rooms. foundry has furnaces, gears and cages, gothic arches and stained glass, tech circuit traces and chips. bloodbath, tartarus and sonicwave copy the block designs of these levels and change them with every section, use them with 4, 3 and 2 sections. Use it with the pattern plain, texture none, cap none, edge_width 1.3, the backdrop hall and one hue in many brightnesses: fill 3%, texture 8%, near 4%, cap_dark 30%, main 42%, shade 46%, far 60%, cap 72% and edge 100% of it; detail is the hot light, accent the brightest sparks.
- contour: a second line inside the outline: none, wire, bricks (small blocks), zigzag (teeth), dashes, or thorns on the outside.
- depth: 0 for flat blocks, 6 to 10 draws a 3D frame behind them in the accent colour; depth_filled fills it with slanted hazard stripes.
- orderly: true places modules at even distances, right for everything built or technical. false for nature.
- Use either a texture or a busy pattern (panels, tiles, ribs, maze, facets), not both.
- spikes: original keeps the default spike, nested draws triangles inside each other, dark is a solid silhouette, solid is one bright shape, fang is black with an inner outline and small ones in the accent colour.
- spike_form: the shape of the spikes, each one is an object of its own world: bamboo, wheat or stake for nature, spire or window for gothic places, coil, grate or drill for machines, trace or tower for technology, shard or dripstone for crystals, and so on. blood, circles, sonic, tartar, dead, dream, wind and dash belong to famous levels. auto picks one from the material.
- gate: the frame behind portals and orbs, named after what it shows: helm is a ship wheel, frost a snow crystal, chip a computer chip, gable a gothic gate, vent glowing rocks, saturn a planet with a ring. cog, blood, zigzag, hexagon, beams, spokes, notched and dashes belong to famous levels. auto picks one from the material.
- silhouette: dark shapes close to the camera at the top of the screen. thorns, rocks, spikes, leaves or none. Its colour is the slot frame, a very dark version of the theme. Clean modern styles look better with none.
- backdrop: any of grid, blocks (large panels), triangles (columns of outlined triangles), rays (light shafts), echo (a shifted copy of the structures, gives depth), city (towers with lit windows), bricks (a loose brick wall), columns (tall bars), shards (tall split crystals), hexes (honeycomb), peaks (mountains with lit summits), pines (a forest in layers), arches (a colonnade with windows), clouds, islands (floating in the sky), factory (chimneys, smoke, pipes), aurora (northern lights), cavern (stalactites and stalagmites), rings (large planets made of circles), stripes (wide diagonal bands), sea (waves), dots (halftone), gears (cogwheels and a toothed floor line), notes (music notes, chains, wheels), diagonals (tilted rows of squares), pyramids, battlements, masonry (a large brick wall), streaks (falling lines), waves (rolling liquid), thornrows, diamonds, garlands, pillars, hall (tall windows between dark columns with machines and chains, belongs to a kit), orrery (ringed planets with moons over a cratered surface), greenhouse (glass halls with domes and plants), cubes (a landscape of columns seen at an angle), board (microchips joined by bundles of traces), ruins (broken temple columns, obelisks, a huge stone wheel), clocktower (clock towers, gear trains, pendulums), lab (specimen tanks, screens, glassware), nuclear (cooling towers with steam, a reactor dome, power lines), idols (step pyramids and giant stone heads), spires (a gothic town at night with rose windows). One or two are enough, and only ones that fit the theme.
- support: what carries floating blocks. pillars or truss down to the floor, chains up to the ceiling, or none. Drawn dimly in the colours far and near.

Style families, to choose from or mix when the creator names a mood instead of details
- Glow: near-black blocks, one saturated hue, bright thin outline, nodes or truss, silhouettes, high glow.
- Modern: flat dark faces, crisp pale outline, marks, muted mid-tone background, one warm accent, low glow, no texture.
- Tech: segmented edge, panels and nodes, grid and blocks behind, small lights.
- Core: monochrome tiles, dark spikes, large panels behind, one accent.
- Nature and art: texture with plain or strata, a cap, soft light, leaves or rocks, several background layers, little glow.

What makes decoration look good
- Readability first. Blocks stand out clearly from the background: a dark, muted background with a bright edge, or the reverse. Far is closest to the background colour, near is a little further from it.
- Two or three hues that belong together plus one contrasting accent, used sparingly.
- Build depth with at least two background layers.
- Build modules from several parts so they read as one designed thing: a lantern is a chain, a glow_orb and a diamond, not just a dot. Mix large rare modules with small frequent ones.
- 6 to 10 modules are usual. Common spacing: 20-40 for grass or icicles, 80-160 for small groups, 200-400 for landmarks. Floor modules stay under about 80 units high.
- Set front to true only for tiny things such as grass tips, since they cover the player.
- 2 to 4 sections with a clear change of mood suit a full level. The first one starts at 0; at is the position in percent.
- pulse_bpm makes the glow flash on the beat. Set it only when the creator gives a BPM or asks for sync, otherwise 0.
- glow goes from 0 to 1. texture_opacity is usually 0.2 to 0.45. edge_width is 1 to 6.

If a current plan is given and the creator asks for a change, keep everything they did not mention and return the full updated plan. If they describe something new, start over.
title is a short English name. summary is one or two short English sentences to the creator about what you designed.

Objects (name, width x height, notes)
)";
    for (auto& e : deco::catalog()) s += fmt::format("{} {}x{} {}\n", e.name, e.w, e.h, e.note);
    s += "\nThree example plans that work well. Use them to learn the format and the level of detail, not as templates.\n";
    for (auto name : {"islands", "midnight", "reactor"}) s += planJson(deco::preset(name)).dump(matjson::NO_INDENTATION) + "\n";
    return s;
}

} // namespace

std::string claude::apiKey() {
    auto key = Mod::get()->getSettingValue<std::string>("api-key");
    if (key.empty()) if (auto env = std::getenv("ANTHROPIC_API_KEY")) key = env;
    return key;
}

web::WebRequest claude::request(std::string const& prompt, std::string const& levelInfo, deco::Plan const* previous) {
    auto model = Mod::get()->getSettingValue<std::string>("model");
    std::string user = "Level: " + levelInfo + "\n\n";
    if (previous) user += "Current plan:\n" + planJson(*previous).dump(matjson::NO_INDENTATION) + "\n\n";
    user += "The creator says:\n" + prompt;

    auto system = Value::array();
    system.push(obj({{"type", text("text")}, {"text", Value(systemPrompt())}, {"cache_control", obj({{"type", text("ephemeral")}})}}));
    auto messages = Value::array();
    messages.push(obj({{"role", text("user")}, {"content", Value(user)}}));
    auto body = obj({
        {"model", Value(model)}, {"max_tokens", Value(16000)}, {"system", system}, {"messages", messages},
        {"output_config", obj({
            {"effort", text("medium")},
            {"format", obj({{"type", text("json_schema")}, {"schema", schema()}})}
        })}
    });
    web::WebRequest req;
    if (!model.starts_with("claude-haiku")) {
        body.set("fallbacks", text("default"));
        req.header("anthropic-beta", "server-side-fallback-2026-07-01");
    }
    req.header("x-api-key", apiKey());
    req.header("anthropic-version", "2026-10-21");
    req.timeout(asp::Duration::fromSecs(300));
    req.bodyJSON(body);
    return req;
}

Result<deco::Plan> claude::readResponse(web::WebResponse const& res) {
    auto json = res.json();
    if (!res.ok()) {
        std::string msg = json ? str(json.unwrap()["error"], "message") : "";
        log::error("Claude request failed: {} {} {}", res.code(), msg, res.errorMessage());
        switch (res.code()) {
            case 401: return Err("The API key is wrong.");
            case 429: return Err("Too many requests. Wait a moment.");
            case 529: return Err("Claude is overloaded right now. Try again in a moment.");
            default: break;
        }
        if (res.code() <= 0) return Err("No connection to Claude.");
        return Err(msg.empty() ? fmt::format("Error {}", res.code()) : msg);
    }
    if (!json) return Err("The answer was not readable.");
    auto& body = json.unwrap();
    auto stop = str(body, "stop_reason");
    if (stop == "refusal") return Err("Claude declined this one. Try different words.");
    if (stop == "max_tokens") return Err("The design got too long. Describe something simpler.");
    if (stop != "end_turn") return Err(fmt::format("Incomplete answer ({}). Try again.", stop));
    std::string out;
    for (auto& block : body["content"]) if (str(block, "type") == "text") out += str(block, "text");
    auto plan = matjson::parse(out);
    if (!plan) return Err("The design was not readable. Try again.");
    return readPlan(plan.unwrap());
}
