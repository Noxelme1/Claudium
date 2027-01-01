#include "Editor.hpp"
#include <Geode/binding/ColorAction.hpp>
#include <Geode/binding/EffectGameObject.hpp>
#include <Geode/binding/GJEffectManager.hpp>
#include <Geode/binding/GJSpriteColor.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/GameLevelManager.hpp>
#include <Geode/binding/LabelGameObject.hpp>
#include <Geode/binding/LevelSettingsObject.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <unordered_set>

using namespace geode::prelude;

// The editor draws blocks that are set to "Hide" like any other, they would cover the deco.
struct $modify(DecoLevelEditorLayer, LevelEditorLayer) {
    struct Fields { std::vector<Ref<GameObject>> covered; };

    bool init(GJGameLevel* level, bool noUI) {
        if (!LevelEditorLayer::init(level, noUI)) return false;
        this->findCovered();
        return true;
    }

    void findCovered();

    void updateVisibility(float dt) {
        LevelEditorLayer::updateVisibility(dt);
        for (auto& o : m_fields->covered) o->setVisible(false);
    }
};

namespace {

// Second editor layer of everything the mod creates. It is saved with the level,
// so the deco can still be removed after reopening it.
constexpr int MARK_DECO = 7771;
constexpr int MARK_HIDDEN = 7772;   // layout objects the mod has hidden: this plus the layer they had before
constexpr int MARK_LAYERS = 1000;
bool isMarked(GameObject* o) { return o->m_editorLayer2 >= MARK_HIDDEN && o->m_editorLayer2 < MARK_HIDDEN + MARK_LAYERS; }

// More loose decoration than this is no layout any more, the level keeps its own look then.
constexpr size_t MAX_DECOR = 2000;

constexpr float GROUND = 90;        // level strings count from the ground, the game from 90 below it

// Plain block pictures without a hitbox, layouts use them as filling.
bool isFiller(GameObject* o) {
    // The plain square is used for everything from pixel art to backgrounds, only the size of a block counts.
    auto usual = [](float scale) { return std::abs(scale) > .8f && std::abs(scale) < 2.2f; };
    switch (o->m_objectID) {
        case 211: return usual(o->getScaleX()) && usual(o->getScaleY());
        case 5: case 66: case 73: case 80: case 94: case 120: case 164: case 174: case 251: case 259: case 266: case 273: return true;
        default: return false;
    }
}

bool isTrigger(GameObject* o) { return o->m_objectType == GameObjectType::Modifier || o->m_objectType == GameObjectType::Special || o->m_isTrigger; }

// Goes by what an object is and not by a list of IDs, so objects the editor does not list work as well.
deco::Kind kindOf(GameObject* o) {
    using enum GameObjectType;
    switch (o->m_objectID) { case 200: case 201: case 202: case 203: case 1334: return deco::Kind::Speed; default: break; }
    if (o->m_objectType == Decoration || o->m_isNoTouch) {
        if (isTrigger(o)) return deco::Kind::Other;
        switch (o->m_objectType) {
            case CollisionObject: case EnterEffectObject: return deco::Kind::Other;
            case Decoration: case Solid: case Breakable: case Slope: case Hazard: case AnimatedHazard: break;
            default: return deco::Kind::Interactive;    // orbs and portals that are only for show
        }
        // Invisible helpers, but item counters are visible.
        if (typeinfo_cast<EffectGameObject*>(o) && !typeinfo_cast<LabelGameObject*>(o)) return deco::Kind::Other;
        if (!o->m_baseColor) return deco::Kind::Interactive;    // cannot be coloured, so it gets light
        return isFiller(o) || o->m_objectType == Slope ? deco::Kind::Filler : deco::Kind::Decor;
    }
    switch (o->m_objectType) {
        case Solid: case Breakable: return deco::Kind::Solid;
        case Slope: return deco::Kind::Slope;
        case Hazard: case AnimatedHazard: return deco::Kind::Hazard;
        case Modifier: case Special: case CollisionObject: case EnterEffectObject: return deco::Kind::Other;
        default: return deco::Kind::Interactive;    // orbs, pads, portals, coins
    }
}

// How bright the main colour of an object is, 0..1.
float brightness(LevelEditorLayer* lel, GameObject* o) {
    if (!o->m_baseColor) return 1;
    int c = o->m_baseColor->m_colorID ? o->m_baseColor->m_colorID : o->m_baseColor->m_defaultColorID;
    if (c == 1010) return 0;
    if (c <= 0 || c == 1005 || c == 1006 || c == 1007 || c > 1009) return 1;
    auto a = lel->m_levelSettings->m_effectManager->getColorAction(c);
    if (!a) return 1;
    return (a->m_fromColor.r * .3f + a->m_fromColor.g * .59f + a->m_fromColor.b * .11f) / 255;
}

std::string groupsOf(GameObject* o) {
    std::string s;
    if (o->m_groups) for (int i = 0; i < o->m_groupCount; i++) s += (s.empty() ? "" : ".") + std::to_string((*o->m_groups)[i]);
    return s;
}

struct Scan { deco::Layout layout; std::vector<GameObject*> source; bool decorated = false; };

Scan scan(LevelEditorLayer* lel) {
    Scan s;
    s.layout.startSpeed = int(lel->m_levelSettings->m_startSpeed);
    static constexpr float ROOM[] {0, 300, 240, 300, 300, 0, 270, 300};     // cube, ship, ball, ufo, wave, robot, spider, swing
    s.layout.startRoom = ROOM[std::clamp(lel->m_levelSettings->m_startMode, 0, 7)];
    // The green line of the last playtest.
    for (auto& p : lel->m_playerPoints) s.layout.trail.push_back({p.x, p.y - GROUND});
    size_t decor = 0;
    for (auto o : CCArrayExt<GameObject*>(lel->m_objects)) {
        if (!o || o->m_editorLayer2 == MARK_DECO) continue;
        auto kind = kindOf(o);
        if (kind == deco::Kind::Other) continue;
        // What the creator has hidden stays hidden and gets no deco. Speed portals still count for the timing of the beat.
        if (o->m_isHide && !isMarked(o) && kind != deco::Kind::Speed) continue;
        auto r = o->getObjectRect();
        deco::LayoutObject l {kind, o->m_objectID, r.getMidX(), r.getMidY() - GROUND, r.size.width, r.size.height,
            o->getPositionX(), o->getPositionY() - GROUND, o->getRotation(), std::abs(o->getScaleY()), o->isFlipY(), o->isFlipX()};
        l.scaleX = std::abs(o->getScaleX());
        l.ow = o->m_width * l.scaleX;
        l.oh = o->m_height * l.scale;
        // Some objects the editor does not list are blocks without a size. There is only the picture to work with.
        if ((kind == deco::Kind::Solid || kind == deco::Kind::Slope) && (l.w < 1 || l.h < 1)) l.kind = kind = o->m_baseColor ? deco::Kind::Decor : deco::Kind::Interactive;
        l.ramp = kind == deco::Kind::Filler && !isFiller(o);
        if (l.ramp && (l.w < 1 || l.h < 1)) l.kind = kind = deco::Kind::Decor;
        if (kind == deco::Kind::Filler && !l.ramp) {
            // Without a hitbox its size is that of the picture.
            l.x = l.px; l.y = l.py;
            l.ow = 30 * l.scaleX; l.oh = 30 * l.scale;
            bool upright = int(std::round(l.rot / 90)) % 2 == 0;
            l.w = upright ? l.ow : l.oh; l.h = upright ? l.oh : l.ow;
        }
        l.warped = std::abs(o->getRotationX() - o->getRotationY()) > .5f;
        l.light = brightness(lel, o);
        l.layer = int(o->m_zLayer != ZLayer::Default ? o->m_zLayer : o->m_defaultZLayer);     // the getter is missing on iOS
        l.groups = groupsOf(o);
        decor += kind == deco::Kind::Decor;
        s.layout.objects.push_back(std::move(l));
        s.source.push_back(o);
    }
    if (decor > MAX_DECOR && !Mod::get()->getSavedValue<bool>("no-limit")) {
        s.decorated = true;
        for (auto& o : s.layout.objects) if (o.kind == deco::Kind::Decor) o.kind = deco::Kind::Other;
    }
    return s;
}

void setColor(LevelEditorLayer* lel, editor::Color const& c) {
    for (auto m : {lel->m_effectManager, lel->m_levelSettings->m_effectManager}) {
        if (!m) continue;
        auto a = m->getColorAction(c.channel);
        if (!a) continue;
        a->m_color = a->m_fromColor = a->m_toColor = c.color;
        a->m_currentOpacity = a->m_fromOpacity = a->m_toOpacity = c.opacity;
        a->m_blending = c.blending;
        a->m_copyID = c.copy;
        a->m_playerColor = c.player;
    }
}
editor::Color getColor(LevelEditorLayer* lel, int channel) {
    auto a = lel->m_levelSettings->m_effectManager->getColorAction(channel);
    return {channel, a->m_fromColor, a->m_fromOpacity, a->m_blending, a->m_copyID, a->m_playerColor};
}

ccColor3B toCC(deco::RGB c) { return {GLubyte(c.r), GLubyte(c.g), GLubyte(c.b)}; }

void addChannels(GameObject* o, std::unordered_set<int>& used) {
    if (o->m_baseColor) used.insert(o->m_baseColor->m_colorID);
    if (o->m_detailColor) used.insert(o->m_detailColor->m_colorID);
    if (auto e = typeinfo_cast<EffectGameObject*>(o)) { used.insert(e->m_targetColor); used.insert(e->m_copyColorID); }
}

// A block of channels that no object and no trigger uses.
int freeChannels(LevelEditorLayer* lel) {
    std::unordered_set<int> used;
    for (auto o : CCArrayExt<GameObject*>(lel->m_objects)) if (o) addChannels(o, used);
    for (int first = 950; first > 0; first--) {
        bool ok = true;
        for (int i = 0; i < deco::CHANNEL_COUNT && ok; i++) ok = !used.contains(first + i);
        if (ok) return first;
    }
    return 0;
}

// Two groups in a row that nothing uses, and all the other free ones.
int freeGroups(LevelEditorLayer* lel, std::vector<int>& spare) {
    std::unordered_set<int> used;
    for (auto o : CCArrayExt<GameObject*>(lel->m_objects)) {
        if (!o) continue;
        if (o->m_groups) for (int i = 0; i < o->m_groupCount; i++) used.insert((*o->m_groups)[i]);
        if (auto e = typeinfo_cast<EffectGameObject*>(o)) { used.insert(e->m_targetGroupID); used.insert(e->m_centerGroupID); }
    }
    for (int first = 9990; first > 0; first--) {
        bool ok = true;
        for (int i = 0; i < deco::GROUP_COUNT && ok; i++) ok = !used.contains(first + i);
        if (!ok) continue;
        for (int g = 9998; g > 0; g--) if (!used.contains(g) && (g < first || g >= first + deco::GROUP_COUNT)) spare.push_back(g);
        return first;
    }
    return 0;
}

// The colours from before the first decoration, for as long as the editor stays open.
editor::Colors s_original;
constexpr std::array<int, 3> LEVEL_CHANNELS {1000, 1001, 1009};     // background, ground 1, ground 2
int s_firstChannel = 0;                                             // of what was placed last

void setColors(LevelEditorLayer* lel, deco::Plan const& plan) {
    auto& c = plan.sections[0].colors;
    setColor(lel, {1000, toCC(c.bg), 1, false, 0, 0});
    setColor(lel, {1001, toCC(c.ground), 1, false, 0, 0});
    setColor(lel, {1009, toCC(c.ground), 1, false, 0, 0});
    for (int i = 0; i < deco::CHANNEL_COUNT; i++)
        setColor(lel, {s_firstChannel + i, toCC(deco::slotColor(c, i)), deco::slotOpacity(plan, i), deco::slotBlending(i), 0, 0});
}

void hide(GameObject* o) {
    if (isMarked(o)) return;
    o->m_isHide = true;
    o->m_editorLayer2 = short(MARK_HIDDEN + (o->m_editorLayer2 < MARK_LAYERS ? o->m_editorLayer2 : 0));
}

// The object once more in the colours of the design. It has no hitbox, the hidden original keeps that.
std::string repaint(LevelEditorLayer* lel, GameObject* o, deco::Paint const& p, int firstChannel) {
    static std::unordered_set<std::string> const replaced {"21", "22", "41", "42", "43", "44", "61", "64", "67", "108", "121", "135"};
    std::string saved = o->getSaveString(lel), s;
    auto parts = utils::string::split(saved, ",");
    for (size_t i = 0; i + 1 < parts.size(); i += 2) {
        if (replaced.contains(parts[i]) || (p.z && (parts[i] == "24" || parts[i] == "25"))) continue;
        s += parts[i] + "," + parts[i + 1] + ",";
    }
    if (p.z) s += fmt::format("24,{},25,{},", p.z, p.zo);
    return s + fmt::format("21,{},22,{},61,{},64,1,67,1,121,1;", firstChannel + p.main, firstChannel + p.detail, MARK_DECO);
}

void refresh(LevelEditorLayer* lel) {
    static_cast<DecoLevelEditorLayer*>(lel)->findCovered();
    lel->levelSettingsUpdated();
    lel->updateLevelColors();
    lel->m_editorUI->updateButtons();
    lel->m_editorUI->updateObjectInfoLabel();
}

size_t removeObjects(LevelEditorLayer* lel) {
    std::vector<Ref<GameObject>> gone;
    for (auto o : CCArrayExt<GameObject*>(lel->m_objects)) {
        if (!o) continue;
        if (o->m_editorLayer2 == MARK_DECO) gone.push_back(o);
        else if (isMarked(o)) { o->m_editorLayer2 -= MARK_HIDDEN; o->m_isHide = false; o->setVisible(true); }
    }
    lel->m_editorUI->deselectAll();
    for (auto& o : gone) lel->removeObject(o, true);
    return gone.size();
}

} // namespace

void DecoLevelEditorLayer::findCovered() {
    auto& list = m_fields->covered;
    list.clear();
    for (auto o : CCArrayExt<GameObject*>(m_objects)) if (o && isMarked(o) && o->m_isHide) list.push_back(o);
}

std::string editor::describe(LevelEditorLayer* lel) {
    auto s = scan(lel);
    size_t solid = 0, slopes = 0, hazards = 0;
    float top = 0;
    std::map<std::string, int> modes;
    for (size_t i = 0; i < s.source.size(); i++) {
        auto& o = s.layout.objects[i];
        solid += o.kind == deco::Kind::Solid;
        slopes += o.kind == deco::Kind::Slope;
        hazards += o.kind == deco::Kind::Hazard;
        top = std::max(top, o.y);
        using enum GameObjectType;
        switch (s.source[i]->m_objectType) {
            case ShipPortal: modes["ship"]++; break;
            case CubePortal: modes["cube"]++; break;
            case BallPortal: modes["ball"]++; break;
            case UfoPortal: modes["ufo"]++; break;
            case WavePortal: modes["wave"]++; break;
            case RobotPortal: modes["robot"]++; break;
            case SpiderPortal: modes["spider"]++; break;
            case SwingPortal: modes["swing"]++; break;
            default: break;
        }
    }
    std::string m;
    for (auto& [name, n] : modes) m += fmt::format(" {} x{}", name, n);
    return fmt::format("{:.0f} blocks long, {:.0f} blocks high, {} solid blocks, {} slopes, {} hazards, mode portals:{}",
        s.layout.length() / 30, top / 30, solid, slopes, hazards, m.empty() ? " none" : m);
}

Result<editor::Report> editor::apply(LevelEditorLayer* lel, deco::Plan const& wanted, uint32_t seed, std::optional<Range> only) {
    if (lel->m_playbackMode != PlaybackMode::Not) return Err("Stop the playtest first.");
    if (wanted.sections.empty()) return Err("The design has no colors.");
    auto s = scan(lel);
    auto plan = wanted;
    float shift = 0;
    s.layout.camera = deco::findCamera(s.layout);       // needs the whole level
    bool played = s.layout.camera.known > 0;
    if (only) {
        // The part becomes a short level of its own. Whole blocks of shift keep it on the grid.
        Scan part;
        part.layout.startSpeed = s.layout.startSpeed;
        shift = std::max(0.f, std::floor((only->from - 150) / 30) * 30);
        for (size_t i = 0; i < s.source.size(); i++) {
            auto o = s.layout.objects[i];
            if (o.x + o.w / 2 < shift || o.x - o.w / 2 > only->to + 150) continue;
            o.x -= shift;
            o.px -= shift;
            part.layout.objects.push_back(o);
            part.source.push_back(s.source[i]);
        }
        part.layout.camera = std::move(s.layout.camera);
        part.layout.camera.shift = shift;
        part.decorated = s.decorated;
        s = std::move(part);
        plan.sections.resize(1);
        plan.pulseBpm = 0;
        plan.motion = false;
        plan.cycleAtPortals = false;
    }
    if (s.layout.objects.empty()) return Err(only ? "Nothing here. Scroll to your layout." : "The level is empty. Build a layout first.");

    removeObjects(lel);
    std::vector<int> spare;
    int first = freeChannels(lel), group = freeGroups(lel, spare);
    if (!first || !group) return Err("No free color channels or groups left.");

    size_t limit = Mod::get()->getSavedValue<bool>("no-limit") ? 10'000'000 : size_t(Mod::get()->getSettingValue<int64_t>("max-objects"));
    auto result = deco::decorate(s.layout, plan, seed, limit, first, group, spare);
    if (result.objects.empty() && result.painted.empty()) return Err("There was nothing to decorate.");
    for (auto& o : result.objects) o.x += shift;

    if (s_original.level != lel->m_level) {
        s_original = {lel->m_level, {}};
        for (int c : LEVEL_CHANNELS) s_original.list.push_back(getColor(lel, c));
    }
    s_firstChannel = first;
    setColors(lel, plan);
    lel->levelSettingsUpdated();

    auto text = deco::toLevelString(result.objects, first, MARK_DECO, group);
    for (auto& p : result.painted) text += repaint(lel, s.source[p.index], p, first);
    auto placed = lel->createObjectsFromString(text, true, true);
    for (auto i : result.covered) hide(s.source[i]);
    refresh(lel);
    return Ok(Report{placed ? placed->count() : 0, result.truncated, s.decorated, played});
}

void editor::recolor(LevelEditorLayer* lel, deco::Plan const& plan) {
    if (!s_firstChannel || plan.sections.empty()) return;
    setColors(lel, plan);
    lel->levelSettingsUpdated();
    lel->updateLevelColors();
}

size_t editor::remove(LevelEditorLayer* lel) {
    if (lel->m_playbackMode != PlaybackMode::Not) return 0;
    auto n = removeObjects(lel);
    if (s_original.level == lel->m_level) {
        for (auto& c : s_original.list) setColor(lel, c);
        s_original = {};
    }
    refresh(lel);
    return n;
}

editor::Range editor::visibleRange(LevelEditorLayer* lel) {
    auto win = CCDirector::get()->getWinSize();
    return {lel->m_objectLayer->convertToNodeSpace({0, 0}).x, lel->m_objectLayer->convertToNodeSpace({win.width, 0}).x};
}

editor::Before editor::remember(LevelEditorLayer* lel) {
    Before b;
    std::unordered_set<int> channels(LEVEL_CHANNELS.begin(), LEVEL_CHANNELS.end());
    for (auto o : CCArrayExt<GameObject*>(lel->m_objects)) {
        if (!o) continue;
        if (isMarked(o)) b.hidden.push_back(o);
        if (o->m_editorLayer2 != MARK_DECO) continue;
        b.deco += std::string(o->getSaveString(lel)) + ";";
        addChannels(o, channels);
    }
    for (int c : channels) if (c > 0) b.colors.push_back(getColor(lel, c));
    b.original = s_original;
    return b;
}

void editor::restoreColors(LevelEditorLayer* lel, Before const& before) {
    for (auto& c : before.colors) setColor(lel, c);
    s_original = before.original;
    refresh(lel);
}

void editor::restore(LevelEditorLayer* lel, Before const& before) {
    removeObjects(lel);
    if (!before.deco.empty()) lel->createObjectsFromString(before.deco, true, true);
    for (auto& o : before.hidden) hide(o);
    restoreColors(lel, before);
}

namespace {
// Triggers that only change how the level looks.
bool isLookTrigger(int id) {
    switch (id) {
        case 29: case 30: case 104: case 105: case 221: case 717: case 718: case 743: case 744: case 899: case 900: case 915:  // colours
        case 1006: case 1007:                                                                   // pulse, alpha
        case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 55: case 56: case 57: case 58: case 59: case 1915:  // enter effects
        case 32: case 33: case 1818: case 1819:                                                 // ghost trail, background effect
        case 2903: case 2999: case 3029: case 3030: case 3031: case 3606: case 3612:            // gradient, background, ground, middleground
        case 3009: case 3010: case 3014: case 3015:                                             // area fade and tint
        case 3017: case 3018: case 3019: case 3020: case 3021: case 3023:            // enter effects of 2.2
            return true;
        default: return id >= 2904 && id <= 2924;                                               // shaders
    }
}

// Decoration is what can neither be touched nor does anything.
bool isDecoration(GameObject* o) {
    if (isLookTrigger(o->m_objectID) || o->m_objectType == GameObjectType::EnterEffectObject) return true;
    if (isTrigger(o) || o->m_objectType == GameObjectType::CollisionObject) return false;
    if (o->m_objectType == GameObjectType::Decoration) return !typeinfo_cast<EffectGameObject*>(o);
    return o->m_isNoTouch;
}

void resetColor(GJSpriteColor* c) {
    if (!c) return;
    c->m_colorID = c->m_defaultColorID;
    c->m_usesHSV = false;
    c->m_hsv = {0, 1, 1, false, false};
}
}

Result<editor::Stripped> editor::makeLayout(LevelEditorLayer* lel, bool showHidden) {
    if (lel->m_playbackMode != PlaybackMode::Not) return Err("Stop the playtest first.");

    // First of all a copy of the level as it is now.
    auto level = lel->m_level;
    std::string text = lel->getLevelString();
    if (text.empty()) return Err("The level could not be saved as a copy. Nothing was changed.");
    if (!text.starts_with("H4sI")) {
        std::string packed = ZipUtils::compressString(text, false, 6, 0);
        if (std::string(ZipUtils::decompressString(packed, false, 0)) != text) return Err("The level could not be saved as a copy. Nothing was changed.");
        text = std::move(packed);
    }
    auto copy = GameLevelManager::get()->createNewLevel();
    if (!copy) return Err("The level could not be saved as a copy. Nothing was changed.");
    copy->m_levelName = std::string(level->m_levelName).substr(0, 13) + " Backup";
    copy->m_levelDesc = level->m_levelDesc;
    copy->m_levelString = text;
    copy->m_audioTrack = level->m_audioTrack;
    copy->m_songID = level->m_songID;
    copy->m_songIDs = level->m_songIDs;
    copy->m_sfxIDs = level->m_sfxIDs;
    copy->m_levelLength = level->m_levelLength;

    Stripped done;
    done.backup = copy->m_levelName;
    done.removed = removeObjects(lel);
    s_original = {};
    s_firstChannel = 0;

    std::vector<Ref<GameObject>> gone;
    std::unordered_set<int> channels;
    for (auto o : CCArrayExt<GameObject*>(lel->m_objects)) {
        if (!o) continue;
        bool decoration = isDecoration(o);
        if (o->m_isHide) {
            if (decoration || isTrigger(o)) { done.hidden += !isTrigger(o); continue; }
            if (showHidden) { o->m_isHide = false; o->setVisible(true); }
            else done.hidden++;
        } else if (decoration) { gone.push_back(o); continue; }
        if (isTrigger(o)) continue;
        // Back to the colours the object has when it is placed, so that nothing is invisible or black on black.
        resetColor(o->m_baseColor);
        resetColor(o->m_detailColor);
        addChannels(o, channels);
        done.kept++;
    }
    done.removed += gone.size();
    for (auto& o : gone) lel->removeObject(o, true);
    // The undo list still knows the objects that are gone.
    lel->m_undoObjects->removeAllObjects();
    lel->m_redoObjects->removeAllObjects();

    for (int c : channels) if (c > 0 && c < 1000) setColor(lel, {c, {255, 255, 255}, 1, false, 0, 0});
    setColor(lel, {1000, {40, 125, 255}, 1, false, 0, 0});
    setColor(lel, {1001, {0, 102, 255}, 1, false, 0, 0});
    setColor(lel, {1009, {0, 102, 255}, 1, false, 0, 0});
    setColor(lel, {1002, {255, 255, 255}, 1, true, 0, 0});
    setColor(lel, {1004, {255, 255, 255}, 1, false, 0, 0});
    refresh(lel);
    return Ok(std::move(done));
}
