#include "Claude.hpp"
#include "Editor.hpp"
#include "ImageFile.hpp"
#include "Song.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/ColorPickPopup.hpp>
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/ui/LoadingSpinner.hpp>
#include <Geode/ui/TextInput.hpp>
#include <Geode/utils/async.hpp>
#include <atomic>
#include <random>
#include <thread>

using namespace geode::prelude;

namespace {
// Phones and tablets get larger buttons, a finger needs more room than a mouse.
constexpr bool MOBILE = GEODE_DESKTOP(false) GEODE_MOBILE(true);

// What was used last in this level, so that a colour or a shuffle can build on it.
struct Session {
    Ref<GJGameLevel> level;
    std::string preset;                 // empty: the plan comes from Claude
    size_t theme = 0;
    std::array<std::optional<deco::RGB>, deco::OWN_COLORS.size()> own;     // colours picked by hand
    std::optional<deco::Plan> plan;
    std::string prompt;
    deco::Beat beat;                    // bpm 0: unknown
    bool listened = false;
} s_session;
int s_tab = 0;                          // of the style list, 0 shows everything

deco::Plan currentPlan() {
    auto p = deco::preset(s_session.preset, s_session.theme);
    for (size_t i = 0; i < s_session.own.size(); i++) if (s_session.own[i]) deco::setOwnColor(p, int(i), *s_session.own[i]);
    return p;
}

ccColor3B cc(deco::RGB c) { return {GLubyte(c.r), GLubyte(c.g), GLubyte(c.b)}; }
constexpr ccColor4F YELLOW {1, .9f, .2f, 1}, BLACK {0, 0, 0, 1};

// The switches in the tools window. They are kept between starts of the game.
struct Option { char const* key; char const* label; bool on; };
constexpr std::array<Option, 8> OPTIONS {{
    {"background", "Background", true}, {"details", "Details", true}, {"supports", "Supports", true},
    {"motion", "Motion", true}, {"color-changes", "Color changes", true}, {"pulse", "Beat pulse", true},
    {"no-limit", "No object limit", false}, {"fixtures", "Orbs and portals", true},
}};
bool enabled(size_t i) { return Mod::get()->getSavedValue<bool>(OPTIONS[i].key, OPTIONS[i].on); }

deco::Plan withOptions(deco::Plan p) {
    if (p.build != deco::Build::None) return p;     // a structure has no deco to switch off
    if (!enabled(0)) { p.background = false; p.frame = deco::Silhouette::None; }
    if (!enabled(1)) p.modules.clear();
    if (!enabled(2)) p.support = deco::Support::None;
    p.fixtures = enabled(7);
    p.motion = enabled(3);
    if (!enabled(4) && !p.sections.empty()) p.sections.resize(1);
    if (!enabled(5)) p.pulseBpm = 0;
    else if (s_session.beat.bpm > 0) { p.pulseBpm = s_session.beat.bpm; p.pulseStart = s_session.beat.start; }
    return p;
}

// Decorates the open level. Returns whether it worked, the player gets told either way.
bool decorate(deco::Plan plan) {
    auto lel = LevelEditorLayer::get();
    if (!lel) return false;
    if (enabled(5) && plan.build == deco::Build::None && !s_session.listened && s_session.beat.bpm == 0) {
        s_session.listened = true;
        if (auto beat = song::listen(lel); beat && beat.unwrap().clarity >= song::CLEAR) s_session.beat = beat.unwrap();
    }
    auto final = withOptions(plan);
    auto res = editor::apply(lel, final, std::random_device{}());
    if (!res) {
        Notification::create(res.unwrapErr(), NotificationIcon::Error, 3)->show();
        return false;
    }
    auto r = res.unwrap();
    auto s = fmt::format("{}: {} objects", plan.title, r.placed);
    if (final.pulseBpm > 0) s += fmt::format(", synced to {:.4g} BPM", final.pulseBpm);
    if (r.truncated) s += ", limit reached";
    if (final.depth) s += ". Playtest to see the depth";
    if (r.played) s += ", along your playtest path";
    if (final.build != deco::Build::None) s += r.played ? ". Any style goes on top of it" : ". Playtest the level first to get more";
    if (r.decorated) s += ". It has deco already, try Tools > Make layout";
    Notification::create(s, NotificationIcon::Success, 3)->show();
    s_session.plan = std::move(plan);
    return true;
}

// Styles marked with a star, kept between starts of the game.
std::vector<std::string> favorites() { return utils::string::split(Mod::get()->getSavedValue<std::string>("favorites"), ","); }
bool isFavorite(std::string const& name) { auto f = favorites(); return std::find(f.begin(), f.end(), name) != f.end(); }
void toggleFavorite(std::string const& name) {
    std::string s;
    bool had = false;
    for (auto& f : favorites()) if (f == name) had = true; else if (!f.empty()) s += (s.empty() ? "" : ",") + f;
    if (!had) s += (s.empty() ? "" : ",") + name;
    Mod::get()->setSavedValue<std::string>("favorites", s);
}

// All, favorites, then the categories. Structures and the old versions of improved styles only show up in their own tabs.
constexpr int TABS = 2 + int(deco::CATEGORY_NAMES.size()), STRUCTURE_TAB = 2 + int(deco::Category::Structure);
std::vector<std::string> stylesIn(int tab) {
    std::vector<std::string> r;
    for (auto& n : deco::presetNames()) if (tab == 0 ? deco::presetCategory(n) < deco::Category::Classic : tab == 1 ? isFavorite(n) : int(deco::presetCategory(n)) == tab - 2) r.push_back(n);
    return r;
}

template <class T>
T* make() {
    auto p = new T();
    if (p->init()) { p->autorelease(); return p; }
    delete p;
    return nullptr;
}

// On a 4:3 screen some windows are wider than the screen. The opening animation would undo the scale.
void fit(Popup* popup, CCNode* layer) {
    float scale = (CCDirector::get()->getWinSize().width - 8) / (layer->getContentWidth() + 12);
    if (scale >= 1) return;
    popup->m_noElasticity = true;
    layer->setScale(scale);
}

// Moves a window up while the keyboard of a phone would cover the text field.
void avoidKeyboard(TextInput* input, CCNode* layer) {
    input->setKeyboardOffsetCallback([layer](float offset) { layer->setPositionY(layer->getPositionY() + offset); });
    input->setKeyboardHideCallback([layer, y = layer->getPositionY()] { layer->setPositionY(y); });
}
}

// An idea in the creator's own words. Needs an API key, everything else works without one.
class IdeaPopup : public Popup {
    TextInput* m_input = nullptr;
    SimpleTextArea* m_status = nullptr;
    LoadingSpinner* m_spinner = nullptr;
    CCMenu* m_menu = nullptr;
    async::TaskHolder<web::WebResponse> m_task;     // closing the popup cancels the request

public:
    bool init() override {
        constexpr float W = 360, H = 210;
        if (!Popup::init(W, H)) return false;
        this->setTitle("Own Idea");

        m_input = TextInput::createMultiline({W - 40, 80}, "What should your level look like?", "chatFont.fnt");
        m_input->setCommonFilter(CommonFilter::Text);
        m_input->setMaxCharCount(600);
        m_input->setString(s_session.prompt);
        m_mainLayer->addChildAtPosition(m_input, Anchor::Center, {0, 24});
        avoidKeyboard(m_input, m_mainLayer);

        m_status = SimpleTextArea::create("", "chatFont.fnt", .65f, W - 60);
        m_status->setAlignment(kCCTextAlignmentCenter);
        m_mainLayer->addChildAtPosition(m_status, Anchor::Center, {0, -38});
        m_spinner = LoadingSpinner::create(26);
        m_spinner->setVisible(false);
        m_mainLayer->addChildAtPosition(m_spinner, Anchor::Center, {0, -38});

        m_menu = CCMenu::create();
        m_menu->setContentSize({W - 30, 40});
        m_menu->setLayout(RowLayout::create()->setGap(8));
        bool key = !claude::apiKey().empty();
        auto spr = ButtonSprite::create(key ? "Decorate" : "Enter key", "goldFont.fnt", "GJ_button_01.png", .8f);
        spr->setScale(.75f);
        m_menu->addChild(CCMenuItemSpriteExtra::create(spr, this, key ? menu_selector(IdeaPopup::onSend) : menu_selector(IdeaPopup::onSettings)));
        m_menu->updateLayout();
        m_mainLayer->addChildAtPosition(m_menu, Anchor::Bottom, {0, 28});

        m_status->setText(key
            ? "Claude designs a style of its own from this. It uses API credit."
            : "Own ideas are designed by Claude and need an API key. All built-in styles work without one.");
        return true;
    }

private:
    void setBusy(bool busy) {
        m_spinner->setVisible(busy);
        m_status->setVisible(!busy);
        m_menu->setEnabled(!busy);
        m_input->setEnabled(!busy);
    }

    void onSettings(CCObject*) {
        this->onClose(nullptr);
        openSettingsPopup(Mod::get());
    }

    void onSend(CCObject*) {
        auto prompt = std::string(utils::string::trim(m_input->getString()));
        if (prompt.empty()) return m_status->setText("Write what it should look like first.");
        s_session.prompt = prompt;
        this->setBusy(true);
        auto req = claude::request(prompt, editor::describe(LevelEditorLayer::get()), s_session.plan ? &*s_session.plan : nullptr);
        m_task.spawn(req.post("https://api.anthropic.com/v1/messages"), [this](web::WebResponse res) {
            this->setBusy(false);
            auto plan = claude::readResponse(res);
            if (!plan) return m_status->setText(plan.unwrapErr());
            if (!decorate(std::move(plan).unwrap())) return;
            s_session.preset.clear();
            this->onClose(nullptr);
        });
    }
};

// Five colours to pick by hand. It sits at the bottom, so the preview above stays visible.
class ColorsPopup : public Popup {
    CCMenu* m_menu = nullptr;
    std::array<CCDrawNode*, deco::OWN_COLORS.size()> m_swatches {};

public:
    bool init() override {
        constexpr float W = 360, H = 104;
        if (!Popup::init(W, H)) return false;
        this->setOpacity(0);
        m_mainLayer->setPositionY(H / 2 + 6);
        this->setTitle("Own Colors", "goldFont.fnt", .55f, 13);

        m_menu = CCMenu::create();
        m_menu->setPosition({0, 0});
        m_mainLayer->addChild(m_menu);
        for (size_t i = 0; i < m_swatches.size(); i++) {
            float x = W / 2 + (float(i) - 2) * 66;
            m_swatches[i] = CCDrawNode::create();
            m_swatches[i]->setContentSize({46, 22});
            auto btn = CCMenuItemSpriteExtra::create(m_swatches[i], this, menu_selector(ColorsPopup::onPick));
            btn->setTag(int(i));
            btn->setPosition({x, 60});
            m_menu->addChild(btn);
            auto label = CCLabelBMFont::create(deco::OWN_COLORS[i], "bigFont.fnt");
            label->limitLabelWidth(60, .3f, .1f);
            label->setPosition({x, 42});
            m_mainLayer->addChild(label);
        }
        auto spr = ButtonSprite::create("Reset", "goldFont.fnt", "GJ_button_05.png", .8f);
        spr->setScale(.5f);
        auto reset = CCMenuItemSpriteExtra::create(spr, this, menu_selector(ColorsPopup::onReset));
        reset->setPosition({W / 2, 18});
        m_menu->addChild(reset);
        this->showColors();
        return true;
    }

private:
    void showColors() {
        auto plan = currentPlan();
        for (size_t i = 0; i < m_swatches.size(); i++) {
            m_swatches[i]->clear();
            m_swatches[i]->drawRect(CCPoint{0, 0}, CCPoint{46, 22}, ccc4FFromccc3B(cc(deco::ownColor(plan.sections[0].colors, int(i)))), 1.5f, s_session.own[i] ? YELLOW : BLACK);
        }
        if (auto lel = LevelEditorLayer::get()) editor::recolor(lel, plan);
    }

    void onPick(CCObject* sender) {
        int i = sender->getTag();
        auto plan = currentPlan();
        auto picker = ColorPickPopup::create(cc(deco::ownColor(plan.sections[0].colors, i)));
        if (!picker) return;
        picker->setCallback([self = Ref(this), i](ccColor4B const& c) {
            s_session.own[i] = deco::RGB{c.r, c.g, c.b};
            self->showColors();
        });
        picker->show();
    }

    void onReset(CCObject*) {
        s_session.own = {};
        this->showColors();
    }
};

// Shows the style on the part of the level that is on screen, with a bar on top to flip through styles and colours.
// It is a popup, so nothing else in the editor can be used until the preview has ended.
class PreviewBar : public Popup {
    std::optional<editor::Before> m_before;
    editor::Range m_range {};
    CCLabelBMFont* m_name = nullptr;
    CCMenu* m_menu = nullptr;
    CCSprite* m_star = nullptr;
    CCLabelBMFont* m_count = nullptr;
    std::vector<CCDrawNode*> m_chips;
    std::vector<CCNode*> m_coloring;    // a structure has no colours

    static constexpr float W = 440, H = 84;

public:
    bool init() override {
        if (!Popup::init(W, H)) return false;
        this->setOpacity(0);
        m_mainLayer->setPositionY(CCDirector::get()->getWinSize().height - H / 2 - 5);
        fit(this, m_mainLayer);

        m_menu = CCMenu::create();
        m_menu->setPosition({0, 0});
        m_mainLayer->addChild(m_menu);

        auto arrow = [&](float x, bool left) {
            auto spr = CCSprite::createWithSpriteFrameName("navArrowBtn_001.png");
            spr->setScale(.42f);
            spr->setFlipX(left);
            auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(PreviewBar::onStyle));
            btn->setTag(left ? -1 : 1);
            btn->setPosition({x, 60});
            m_menu->addChild(btn);
        };
        arrow(40, true);
        arrow(214, false);
        m_star = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
        m_star->setScale(.95f);
        auto star = CCMenuItemSpriteExtra::create(m_star, this, menu_selector(PreviewBar::onStar));
        star->setPosition({245, 60});
        m_menu->addChild(star);
        m_count = CCLabelBMFont::create("", "chatFont.fnt");
        m_count->setScale(.5f);
        m_count->setOpacity(170);
        m_count->setPosition({127, 45});
        m_mainLayer->addChild(m_count);
        m_name = CCLabelBMFont::create("", "bigFont.fnt");
        m_name->setPosition({127, 62});
        m_mainLayer->addChild(m_name);

        auto button = [&](char const* label, char const* bg, float x, SEL_MenuHandler cb) {
            auto spr = ButtonSprite::create(label, "goldFont.fnt", bg, .8f);
            spr->setScale(.62f);
            auto btn = CCMenuItemSpriteExtra::create(spr, this, cb);
            btn->setPosition({x, 60});
            m_menu->addChild(btn);
            return btn;
        };
        button("Use", "GJ_button_01.png", 304, menu_selector(PreviewBar::onUse));
        m_coloring.push_back(button("Colors", "GJ_button_02.png", 384, menu_selector(PreviewBar::onColors)));

        auto& themes = deco::themes();
        for (size_t i = 0; i < themes.size(); i++) {
            auto chip = CCDrawNode::create();
            chip->setContentSize({22, 22});
            m_chips.push_back(chip);
            auto btn = CCMenuItemSpriteExtra::create(chip, this, menu_selector(PreviewBar::onTheme));
            btn->setTag(int(i));
            btn->setPosition({W / 2 + (float(i) - (themes.size() - 1) / 2.f) * 31, 24});
            m_menu->addChild(btn);
            m_coloring.push_back(btn);
        }
        return true;
    }

    // Returns false if there is nothing to show here. The level is unchanged then.
    bool start() {
        auto lel = LevelEditorLayer::get();
        m_range = editor::visibleRange(lel);
        m_before = editor::remember(lel);
        if (this->refresh()) return true;
        editor::restore(lel, *m_before);
        return false;
    }

    // The X, Escape and the back button all end up here.
    void onClose(CCObject* sender) override {
        if (auto lel = LevelEditorLayer::get(); lel && m_before) editor::restore(lel, *m_before);
        m_before.reset();
        Popup::onClose(sender);
    }

private:
    bool refresh() {
        // The same seed each time, so that only the style changes.
        editor::restoreStructure(LevelEditorLayer::get(), *m_before);
        auto res = editor::apply(LevelEditorLayer::get(), withOptions(currentPlan()), 7, m_range);
        if (!res) {
            Notification::create(res.unwrapErr(), NotificationIcon::Error, 3)->show();
            return false;
        }
        this->label();
        return true;
    }

    void label() {
        auto& themes = deco::themes();
        auto s = deco::preset(s_session.preset).title;
        if (deco::presetCategory(s_session.preset) == deco::Category::Classic) s += " (Classic)";
        bool structure = deco::presetCategory(s_session.preset) == deco::Category::Structure;
        for (auto n : m_coloring) n->setVisible(!structure);
        if (s_session.theme && !structure) s += fmt::format(" - {}", themes[s_session.theme].name);
        m_name->setString(s.c_str());
        m_name->limitLabelWidth(142, .5f, .1f);
        auto names = styles();
        size_t at = std::find(names.begin(), names.end(), s_session.preset) - names.begin();
        m_count->setString((at < names.size() ? fmt::format("{} of {}", at + 1, names.size()) : std::string()).c_str());
        m_star->setColor(isFavorite(s_session.preset) ? ccColor3B{255, 255, 255} : ccColor3B{90, 90, 90});
        auto original = deco::preset(s_session.preset).sections[0].colors;
        for (size_t i = 0; i < m_chips.size(); i++) {
            auto color = [&](int role) {
                auto c = i ? themes[i].swatch(role) : deco::ownColor(original, role == 0 ? 0 : role == 1 ? 4 : 3);
                return ccc4FFromccc3B(cc(c));
            };
            m_chips[i]->clear();
            m_chips[i]->drawCircle({11, 11}, 9.5f, color(0), 1.5f, i == s_session.theme ? YELLOW : BLACK, 32);
            m_chips[i]->drawDot({7.5f, 11}, 3.6f, color(1));
            m_chips[i]->drawDot({14.5f, 11}, 3.6f, color(2));
        }
    }

    // The arrows stay inside of the tab the style was picked from.
    static std::vector<std::string> styles() {
        auto names = stylesIn(s_tab);
        return names.empty() ? stylesIn(0) : names;
    }

    void onStar(CCObject*) {
        toggleFavorite(s_session.preset);
        this->label();
    }

    void onStyle(CCObject* sender) {
        auto names = styles();
        auto old = s_session.preset;
        auto at = std::find(names.begin(), names.end(), old);
        // A style that has just lost its star is not in the list any more.
        size_t i = at == names.end() ? (sender->getTag() > 0 ? names.size() - 1 : 0) : at - names.begin();
        s_session.preset = names[(i + names.size() + sender->getTag()) % names.size()];
        if (!this->refresh()) s_session.preset = old;
    }

    void onTheme(CCObject* sender) {
        s_session.theme = size_t(sender->getTag());
        s_session.own = {};
        editor::recolor(LevelEditorLayer::get(), currentPlan());
        this->label();
    }

    void onColors(CCObject*) { if (auto p = make<ColorsPopup>()) p->show(); }

    void onUse(CCObject*) {
        auto lel = LevelEditorLayer::get();
        editor::restoreStructure(lel, *m_before);
        editor::restoreColors(lel, *m_before);      // so that "Remove" brings back the real ones later
        if (!decorate(currentPlan())) return this->onClose(nullptr);
        m_before.reset();
        this->onClose(nullptr);
    }
};

// Turns a finished level back into a layout.
class LayoutPopup : public Popup {
    CCMenuItemToggler* m_hidden = nullptr;

public:
    bool init() override {
        constexpr float W = 340, H = 196;
        if (!Popup::init(W, H)) return false;
        this->setTitle("Make Layout");
        auto text = SimpleTextArea::create(
            "Deletes all decoration and color effects of this level. Everything with a hitbox, hidden objects and gameplay triggers stay.\n\nA copy of the level is saved to your created levels first.",
            "chatFont.fnt", .7f, W - 50);
        text->setAlignment(kCCTextAlignmentCenter);
        m_mainLayer->addChildAtPosition(text, Anchor::Center, {0, 26});
        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        m_mainLayer->addChild(menu);
        m_hidden = CCMenuItemToggler::createWithStandardSprites(this, nullptr, .6f);
        m_hidden->setPosition({98, 66});
        menu->addChild(m_hidden);
        auto label = CCLabelBMFont::create("Show hidden blocks", "bigFont.fnt");
        label->setAnchorPoint({0, .5f});
        label->setScale(.4f);
        label->setPosition({113, 66});
        m_mainLayer->addChild(label);
        auto spr = ButtonSprite::create("Make layout", "goldFont.fnt", "GJ_button_06.png", .8f);
        spr->setScale(.75f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(LayoutPopup::onMake));
        btn->setPosition({W / 2, 30});
        menu->addChild(btn);
        return true;
    }

private:
    void onMake(CCObject*) {
        auto lel = LevelEditorLayer::get();
        if (!lel) return;
        auto res = editor::makeLayout(lel, m_hidden->isToggled());
        if (!res) return Notification::create(res.unwrapErr(), NotificationIcon::Error, 3)->show();
        auto r = res.unwrap();
        s_session.plan.reset();
        auto s = fmt::format("{} objects deleted, {} kept", r.removed, r.kept);
        if (r.hidden) s += fmt::format(" ({} hidden)", r.hidden);
        Notification::create(s + fmt::format(". Copy: {}", r.backup), NotificationIcon::Success, 5)->show();
        this->onClose(nullptr);
    }
};

// Rebuilds a picture with objects, or several as an animation. What was chosen last stays until the game is closed.
struct PictureChoice {
    std::vector<deco::Picture> source;
    deco::Mosaic result;
    std::vector<deco::Focus> focus;     // spots that get more detail
    size_t count = 2;
    int blocks = 10;                    // height in the level
    size_t speed = 3;
    bool loop = true;
} s_picture;

class PicturePopup : public Popup {
    // The work happens in a thread of its own, which only ever touches this.
    struct Job { std::atomic<bool> stop = false, done = false; std::atomic<float> progress = 0; deco::Mosaic result; std::vector<deco::Picture> preview; };
    std::shared_ptr<Job> m_job;
    async::TaskHolder<utils::file::PickManyResult> m_pick;
    CCSprite* m_view = nullptr;
    CCDrawNode* m_spots = nullptr;
    CCLabelBMFont *m_note = nullptr, *m_count = nullptr, *m_height = nullptr;
    CCNode *m_place = nullptr, *m_clear = nullptr;
    std::vector<CCNode*> m_motion;      // only for animations
    std::vector<Ref<CCTexture2D>> m_frames;
    CCLabelBMFont* m_speed = nullptr;
    float m_time = 0;
    size_t m_shown = 0;

    static constexpr float W = 430, H = 262, VIEW_W = 272, VIEW_H = 168;
    static constexpr std::array<int, 8> COUNTS {1000, 2000, 3000, 4000, 6000, 8000, 12000, 20000};
    static constexpr std::array<float, 9> SPEEDS {.05f, .1f, .15f, .2f, .3f, .5f, 1, 2, 4};     // seconds per picture
    static constexpr size_t MOST = 60;
    static constexpr CCPoint VIEW {14 + VIEW_W / 2, 58 + VIEW_H / 2};

public:
    bool init() override {
        if (!Popup::init(W, H)) return false;
        fit(this, m_mainLayer);
        this->setTitle("Picture (experimental)", "goldFont.fnt", .65f, 16);
        auto back = CCScale9Sprite::create("square02b_001.png");
        back->setScale(.5f);
        back->setContentSize({VIEW_W * 2 + 8, VIEW_H * 2 + 8});
        back->setColor({0, 0, 0});
        back->setOpacity(75);
        back->setPosition(VIEW);
        m_mainLayer->addChild(back);
        m_view = CCSprite::create();
        m_view->setPosition(VIEW);
        m_mainLayer->addChild(m_view);
        m_spots = CCDrawNode::create();
        m_mainLayer->addChild(m_spots);

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        m_mainLayer->addChild(menu);
        auto button = [&](char const* label, char const* bg, float x, float y, float scale, SEL_MenuHandler cb) {
            auto spr = ButtonSprite::create(label, "goldFont.fnt", bg, .8f);
            spr->setScale(scale);
            auto btn = CCMenuItemSpriteExtra::create(spr, this, cb);
            btn->setPosition({x, y});
            menu->addChild(btn);
            return btn;
        };
        float const x = (14 + VIEW_W + W) / 2;
        button("Choose", "GJ_button_02.png", x, 218, .7f, menu_selector(PicturePopup::onChoose));
        auto text = [&](char const* s, char const* font, float scale, float y) {
            auto label = CCLabelBMFont::create(s, font);
            label->setScale(scale);
            label->setPosition({x, y});
            m_mainLayer->addChild(label);
            return label;
        };
        auto row = [&](char const* name, float y, SEL_MenuHandler cb) {
            text(name, "goldFont.fnt", .42f, y + 19);
            for (int side : {-1, 1}) {
                auto spr = CCSprite::createWithSpriteFrameName("navArrowBtn_001.png");
                spr->setScale(MOBILE ? .42f : .32f);
                spr->setFlipX(side < 0);
                auto btn = CCMenuItemSpriteExtra::create(spr, this, cb);
                btn->setTag(side);
                btn->setPosition({x + side * 52.f, y});
                menu->addChild(btn);
            }
            return text("", "bigFont.fnt", .4f, y);
        };
        m_count = row("Max. objects", 172, menu_selector(PicturePopup::onCount));
        m_height = row("Height", 132, menu_selector(PicturePopup::onHeight));
        size_t const labels = m_mainLayer->getChildrenCount(), arrows = menu->getChildrenCount();
        m_speed = row("Each picture", 92, menu_selector(PicturePopup::onSpeed));
        auto loop = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(PicturePopup::onLoop), .45f);
        loop->setPosition({x - 26, 64});
        loop->toggle(s_picture.loop);
        menu->addChild(loop);
        auto name = text("Loop", "bigFont.fnt", .35f, 64);
        name->setPositionX(x + 10);
        for (size_t i = labels; i < m_mainLayer->getChildrenCount(); i++) m_motion.push_back(static_cast<CCNode*>(m_mainLayer->getChildren()->objectAtIndex(unsigned(i))));
        for (size_t i = arrows; i < menu->getChildrenCount(); i++) m_motion.push_back(static_cast<CCNode*>(menu->getChildren()->objectAtIndex(unsigned(i))));
        m_clear = button("Clear spots", "GJ_button_05.png", x, 24, .5f, menu_selector(PicturePopup::onClear));
        m_place = button("Place", "GJ_button_01.png", W / 2 - 50, 24, .75f, menu_selector(PicturePopup::onPlace));
        button("Remove", "GJ_button_06.png", W / 2 + 50, 24, .75f, menu_selector(PicturePopup::onRemove));
        m_note = CCLabelBMFont::create("", "chatFont.fnt");
        m_note->setPosition({VIEW.x, 47});
        m_mainLayer->addChild(m_note);

        this->showNumbers();
        if (s_picture.source.empty()) this->note("Choose a PNG, JPG or WebP, or several for an animation.");
        else if (s_picture.result.w) { this->display(draw(s_picture.result)); this->noteResult(); }
        else this->build();
        this->scheduleUpdate();
        return true;
    }

    ~PicturePopup() override { if (m_job) m_job->stop = true; }

    void update(float dt) override {
        if (m_frames.size() > 1 && (m_time += dt) >= SPEEDS[s_picture.speed]) { m_time = 0; this->turn((m_shown + 1) % m_frames.size()); }
        if (!m_job) return;
        if (!m_job->done) return this->note(fmt::format("Working... {}%", int(m_job->progress * 100)));
        auto job = std::exchange(m_job, nullptr);
        s_picture.result = std::move(job->result);
        m_place->setVisible(s_picture.result.w > 0);
        if (!s_picture.result.w) return this->note("This picture could not be used.");
        this->display(job->preview);
        this->noteResult();
    }

    // A tap on the picture marks a spot that matters, like a face.
    bool ccTouchBegan(CCTouch* touch, CCEvent* event) override {
        auto size = m_view->getContentSize();
        auto at = m_view->convertToNodeSpace(touch->getLocation());
        if (!s_picture.source.empty() && size.width > 0 && at.x >= 0 && at.y >= 0 && at.x <= size.width && at.y <= size.height) {
            if (s_picture.focus.size() >= 8) s_picture.focus.erase(s_picture.focus.begin());
            s_picture.focus.push_back({at.x / size.width, 1 - at.y / size.height});
            this->build();
            return true;
        }
        return Popup::ccTouchBegan(touch, event);
    }

private:
    void note(std::string const& s) {
        m_note->setString(s.c_str());
        m_note->limitLabelWidth(VIEW_W, .55f, .1f);
    }
    void noteResult() {
        size_t n = s_picture.result.shapes.size();
        if (size_t t = s_picture.result.frames; t > 1) return this->note(fmt::format("{} pictures, {} objects. Playtest the level to see it move.", t, n + deco::triggerCount(int(t))));
        this->note(n > 5000 ? fmt::format("{} objects. So many in one place can lag or fail to upload.", n) : fmt::format("{} objects. Tap what matters most to sharpen it, like a face.", n));
    }

    void showNumbers() {
        m_count->setString(fmt::format("{}", COUNTS[s_picture.count]).c_str());
        m_height->setString(fmt::format("{} blocks", s_picture.blocks).c_str());
        m_height->limitLabelWidth(78, .4f, .1f);
        m_place->setVisible(s_picture.result.w > 0);
        m_clear->setVisible(!s_picture.focus.empty());
        for (auto n : m_motion) n->setVisible(s_picture.source.size() > 1);
        m_speed->setString(fmt::format("{:g} s", SPEEDS[s_picture.speed]).c_str());
    }

    static std::vector<deco::Picture> draw(deco::Mosaic const& m) {
        std::vector<deco::Picture> out;
        for (int f = 0; f < m.frames; f++) out.push_back(deco::drawMosaic(m, m.frames > 1 ? 480 : 720, f));
        return out;
    }

    void display(std::vector<deco::Picture> const& list) {
        m_frames.clear();
        for (auto& p : list) {
            auto texture = new CCTexture2D();
            texture->autorelease();
            if (!texture->initWithData(p.rgba.data(), kCCTexture2DPixelFormat_RGBA8888, p.w, p.h, CCSize{float(p.w), float(p.h)})) continue;
            texture->setAntiAliasTexParameters();
            m_frames.push_back(texture);
        }
        m_time = 0;
        if (!m_frames.empty()) this->turn(0);
    }

    void turn(size_t frame) {
        m_shown = frame;
        m_view->setTexture(m_frames[frame]);
        auto size = m_frames[frame]->getContentSize();
        m_view->setTextureRect({0, 0, size.width, size.height});
        m_view->setBlendFunc({GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA});
        float scale = std::min(VIEW_W / size.width, VIEW_H / size.height);
        m_view->setScale(scale);
        m_spots->clear();
        for (auto& f : s_picture.focus) m_spots->drawCircle(VIEW + CCPoint{(f.x - .5f) * size.width * scale, (.5f - f.y) * size.height * scale}, 5, {0, 0, 0, 0}, 1, YELLOW, 24);
    }

    // Starts over with the current choice. What is still running is dropped.
    void build() {
        if (m_job) m_job->stop = true;
        s_picture.result = {};
        this->showNumbers();
        if (s_picture.source.empty()) return;
        std::vector<deco::Picture> shown;
        for (auto& p : s_picture.source) shown.push_back(deco::shrink(p, s_picture.source.size() > 1 ? 480 : 960));
        this->display(shown);
        m_job = std::make_shared<Job>();
        std::thread([job = m_job, source = s_picture.source, focus = s_picture.focus, count = size_t(COUNTS[s_picture.count])] {
            auto m = deco::buildMosaic(source, count - deco::triggerCount(int(source.size())), focus, [&](float f) { job->progress = f; return !job->stop; });
            if (!job->stop) { job->preview = draw(m); job->result = std::move(m); }
            job->done = true;
        }).detach();
    }

    void onChoose(CCObject*) {
        utils::file::FilePickOptions options;
        options.filters.push_back({"Pictures", {"*.png", "*.jpg", "*.jpeg", "*.webp", "*.bmp"}});
        m_pick.spawn(utils::file::pickMany(std::move(options)), [this](utils::file::PickManyResult res) {
            if (!res) return this->note(res.unwrapErr());
            auto paths = std::move(res).unwrap();
            if (paths.empty()) return;
            if (paths.size() > MOST) return this->note(fmt::format("Choose {} pictures at most.", MOST));
            // Played in the order of their names, 2 comes before 10.
            auto name = [](auto const& path) { auto s = path.string(); return s.substr(s.find_last_of("/\\") + 1); };
            auto before = [&](auto const& p, auto const& q) {
                auto a = name(p), b = name(q);
                size_t i = 0, j = 0;
                auto digit = [](char c) { return c >= '0' && c <= '9'; };
                while (i < a.size() && j < b.size()) {
                    if (digit(a[i]) && digit(b[j])) {
                        while (i < a.size() && a[i] == '0') i++;
                        while (j < b.size() && b[j] == '0') j++;
                        size_t m = i, n = j;
                        while (m < a.size() && digit(a[m])) m++;
                        while (n < b.size() && digit(b[n])) n++;
                        if (m - i != n - j) return m - i < n - j;
                        if (int c = a.compare(i, m - i, b, j, n - j)) return c < 0;
                        i = m; j = n;
                    } else if (a[i] != b[j]) return static_cast<unsigned char>(a[i]) < static_cast<unsigned char>(b[j]);
                    else i++, j++;
                }
                return a.size() - i < b.size() - j;
            };
            std::sort(paths.begin(), paths.end(), before);
            std::vector<deco::Picture> list;
            for (auto& path : paths) {
                auto data = utils::file::readBinary(path);
                if (!data) return this->note("A file could not be read.");
                auto p = readPicture(data.unwrap());
                if (p.w < 2 || p.h < 2) return this->note(fmt::format("The game can't read {}.", name(path)));
                list.push_back(deco::shrink(p, paths.size() > 1 ? 960 : 1600));
            }
            s_picture.source = std::move(list);
            s_picture.focus.clear();
            this->build();
        });
    }

    void onCount(CCObject* sender) {
        s_picture.count = size_t(std::clamp(int(s_picture.count) + sender->getTag(), 0, int(COUNTS.size()) - 1));
        this->build();
    }
    void onHeight(CCObject* sender) {
        s_picture.blocks = std::clamp(s_picture.blocks + sender->getTag() * (s_picture.blocks + sender->getTag() > 20 ? 5 : 1), 3, 60);
        this->showNumbers();
    }
    void onSpeed(CCObject* sender) {
        s_picture.speed = size_t(std::clamp(int(s_picture.speed) + sender->getTag(), 0, int(SPEEDS.size()) - 1));
        this->showNumbers();
    }
    void onLoop(CCObject* sender) { s_picture.loop = !static_cast<CCMenuItemToggler*>(sender)->isToggled(); }
    void onClear(CCObject*) { s_picture.focus.clear(); this->build(); }

    void onPlace(CCObject*) {
        auto lel = LevelEditorLayer::get();
        if (!lel || !s_picture.result.w) return;
        auto res = editor::placePicture(lel, s_picture.result, s_picture.blocks * 30.f, SPEEDS[s_picture.speed], s_picture.loop);
        if (!res) return Notification::create(res.unwrapErr(), NotificationIcon::Error, 3)->show();
        Notification::create(fmt::format("Picture: {} objects, selected so you can move it", res.unwrap()), NotificationIcon::Success, 3)->show();
        this->onClose(nullptr);
    }

    void onRemove(CCObject*) {
        createQuickPopup("Remove", "Delete <cy>all pictures</c> Claudium placed in this level?", "No", "Yes", [](auto, bool yes) {
            auto lel = LevelEditorLayer::get();
            if (yes && lel) Notification::create(fmt::format("{} objects removed", editor::removePictures(lel)), NotificationIcon::Success)->show();
        });
    }
};

// Switches for the parts of a decoration, and the tempo for the pulse.
class ToolsPopup : public Popup {
    TextInput* m_bpm = nullptr;
    CCLabelBMFont* m_note = nullptr;

public:
    bool init() override {
        constexpr float W = 320, H = 262;
        if (!Popup::init(W, H)) return false;
        this->setTitle("Tools");
        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        m_mainLayer->addChild(menu);
        for (size_t i = 0; i < OPTIONS.size(); i++) {
            float x = i % 2 ? 180.f : 36.f, y = 208 - float(i / 2) * 28;
            auto box = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(ToolsPopup::onSwitch), .6f);
            box->toggle(enabled(i));
            box->setTag(int(i));
            box->setPosition({x, y});
            menu->addChild(box);
            auto label = CCLabelBMFont::create(OPTIONS[i].label, "bigFont.fnt");
            label->setAnchorPoint({0, .5f});
            label->limitLabelWidth(108, .42f, .1f);
            label->setPosition({x + 15, y});
            m_mainLayer->addChild(label);
        }
        auto label = CCLabelBMFont::create("BPM", "bigFont.fnt");
        label->setScale(.45f);
        label->setPosition({62, 90});
        m_mainLayer->addChild(label);
        m_bpm = TextInput::create(70, "auto", "bigFont.fnt");
        m_bpm->setCommonFilter(CommonFilter::Float);
        m_bpm->setMaxCharCount(6);
        m_bpm->setPosition({124, 90});
        if (s_session.beat.bpm > 0) m_bpm->setString(fmt::format("{:.5g}", s_session.beat.bpm));
        m_bpm->setCallback([](std::string const& s) {
            float v = utils::numFromString<float>(s).unwrapOr(0);
            // Typing a tempo keeps the first beat that was found in the song.
            s_session.beat.bpm = v >= 30 && v <= 400 ? v : 0;
        });
        m_mainLayer->addChild(m_bpm);
        avoidKeyboard(m_bpm, m_mainLayer);
        auto spr = ButtonSprite::create("Detect", "goldFont.fnt", "GJ_button_02.png", .8f);
        spr->setScale(.6f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(ToolsPopup::onDetect));
        btn->setPosition({220, 90});
        menu->addChild(btn);
        auto strip = ButtonSprite::create("Make layout", "goldFont.fnt", "GJ_button_04.png", .8f);
        strip->setScale(.65f);
        auto layout = CCMenuItemSpriteExtra::create(strip, this, menu_selector(ToolsPopup::onLayout));
        layout->setPosition({98, 52});
        menu->addChild(layout);
        auto paint = ButtonSprite::create("Picture", "goldFont.fnt", "GJ_button_04.png", .8f);
        paint->setScale(.65f);
        auto picture = CCMenuItemSpriteExtra::create(paint, this, menu_selector(ToolsPopup::onPicture));
        picture->setPosition({226, 52});
        menu->addChild(picture);
        m_note = CCLabelBMFont::create("", "chatFont.fnt");
        m_note->setPosition({W / 2, 22});
        m_mainLayer->addChild(m_note);
        this->note("Changes apply to the next preview or decoration.");
        return true;
    }

private:
    void note(std::string const& s) {
        m_note->setString(s.c_str());
        m_note->limitLabelWidth(280, .6f, .1f);
    }

    void onSwitch(CCObject* sender) {
        auto box = static_cast<CCMenuItemToggler*>(sender);
        Mod::get()->setSavedValue<bool>(OPTIONS[box->getTag()].key, !box->isToggled());   // it flips after this call
    }

    void onLayout(CCObject*) { if (auto p = make<LayoutPopup>()) p->show(); }

    void onPicture(CCObject*) {
        // The other windows would only be in the way of the picture.
        Ref<ToolsPopup> keep = this;
        this->onClose(nullptr);
        if (auto main = typeinfo_cast<FLAlertLayer*>(CCScene::get()->getChildByID("main-window"_spr))) main->keyBackClicked();
        if (auto p = make<PicturePopup>()) p->show();
    }

    void onDetect(CCObject*) {
        auto beat = song::listen(LevelEditorLayer::get());
        if (!beat) return this->note(beat.unwrapErr());
        s_session.beat = beat.unwrap();
        s_session.listened = true;
        m_bpm->setString(fmt::format("{:.5g}", s_session.beat.bpm));
        this->note(s_session.beat.clarity >= song::CLEAR ? "Found a clear beat." : "Not sure about this one. Check it by ear.");
    }
};

class DecoPopup : public Popup {
    static constexpr float W = MOBILE ? 518 : 440, H = 276, CARD_W = 78, CARD_H = 44, SIDE = MOBILE ? 160 : 82;
    static constexpr int TAB_COLUMNS = MOBILE ? 2 : 1, TAB_ROWS = (TABS + TAB_COLUMNS - 1) / TAB_COLUMNS;
    static constexpr size_t PER_PAGE = 12;
    CCMenu* m_grid = nullptr;
    CCMenu* m_tabs = nullptr;
    CCLabelBMFont* m_pages = nullptr;
    CCLabelBMFont* m_empty = nullptr;
    std::array<CCNode*, 2> m_arrows {};
    std::vector<std::string> m_names;
    size_t m_page = 0;

public:
    bool init() override {
        if (!Popup::init(W, H)) return false;
        fit(this, m_mainLayer);
        auto lel = LevelEditorLayer::get();
        if (s_session.level != lel->m_level) s_session = {lel->m_level};

        this->setTitle("Claudium");
        this->setID("main-window"_spr);
        auto logo = CCSprite::create("button.png"_spr);
        logo->setScale(24 / logo->getContentHeight());
        m_mainLayer->addChildAtPosition(logo, Anchor::Top, {-72, -17});

        // Dark fields behind the tabs, the styles and the buttons.
        auto field = [&](float x, float y, float w, float h) {
            auto bg = CCScale9Sprite::create("square02b_001.png");
            bg->setScale(.5f);
            bg->setContentSize({w * 2, h * 2});
            bg->setColor({0, 0, 0});
            bg->setOpacity(75);
            bg->setPosition({x + w / 2, y + h / 2});
            m_mainLayer->addChild(bg);
        };
        field(10, 44, SIDE - 8, 196);
        field(SIDE + 8, 44, W - SIDE - 18, 196);
        field(10, 9, W - 20, 31);

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        m_mainLayer->addChild(menu);
        m_tabs = CCMenu::create();
        m_tabs->setPosition({0, 0});
        m_mainLayer->addChild(m_tabs);
        m_grid = CCMenu::create();
        m_grid->setPosition({0, 0});
        m_mainLayer->addChild(m_grid);

        for (int side : {0, 1}) {
            auto spr = CCSprite::createWithSpriteFrameName("navArrowBtn_001.png");
            spr->setScale(MOBILE ? .42f : .25f);
            spr->setFlipX(side == 0);
            auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(DecoPopup::onPage));
            btn->setTag(side ? 1 : -1);
            btn->setPosition({middle() + (side ? 1.f : -1.f) * (MOBILE ? 46 : 32), 54});
            menu->addChild(btn);
            m_arrows[side] = btn;
        }
        m_pages = CCLabelBMFont::create("", "bigFont.fnt");
        m_pages->setScale(.32f);
        m_pages->setPosition({middle(), 54.5f});
        m_mainLayer->addChild(m_pages);
        m_empty = CCLabelBMFont::create("Tap the star in a preview to keep a style here.", "chatFont.fnt");
        m_empty->setScale(.7f);
        m_empty->setPosition({middle(), 148});
        m_mainLayer->addChild(m_empty);

        auto button = [&](char const* label, char const* bg, float x, SEL_MenuHandler cb) {
            auto spr = ButtonSprite::create(label, "goldFont.fnt", bg, .8f);
            spr->setScale(MOBILE ? .64f : .56f);
            auto btn = CCMenuItemSpriteExtra::create(spr, this, cb);
            btn->setPosition({x * W / 440, 24.5f});
            menu->addChild(btn);
        };
        button("Shuffle", "GJ_button_02.png", 60, menu_selector(DecoPopup::onShuffle));
        button("Structure", "GJ_button_04.png", 166, menu_selector(DecoPopup::onStructure));
        button("Tools", "GJ_button_05.png", 275, menu_selector(DecoPopup::onTools));
        button("Remove", "GJ_button_06.png", 350, menu_selector(DecoPopup::onRemove));
        auto gear = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
        gear->setScale(MOBILE ? .48f : .4f);
        auto btn = CCMenuItemSpriteExtra::create(gear, this, menu_selector(DecoPopup::onSettings));
        btn->setPosition({W - 27, 24.5f});
        menu->addChild(btn);

        this->showTab(s_tab);
        return true;
    }

private:
    static float middle() { return (SIDE + 8 + W - 10) / 2; }

    void showTab(int tab) {
        s_tab = tab;
        m_tabs->removeAllChildren();
        float step = 189.f / TAB_ROWS, h = step - 4, w = (SIDE - 14 - 4 * (TAB_COLUMNS - 1)) / TAB_COLUMNS;
        for (int i = 0; i < TABS; i++) {
            auto node = CCNode::create();
            node->setContentSize({w, h});
            bool on = i == tab;
            auto bg = CCScale9Sprite::create("square02b_001.png");
            bg->setScale(.4f);
            bg->setContentSize({w / .4f, h / .4f});
            bg->setColor(on ? ccColor3B{255, 190, 60} : ccColor3B{0, 0, 0});
            bg->setOpacity(on ? 255 : 90);
            bg->setPosition({w / 2, h / 2});
            node->addChild(bg);
            auto label = CCLabelBMFont::create(i == 0 ? "All" : i == 1 ? "Favorites" : deco::CATEGORY_NAMES[i - 2], "bigFont.fnt");
            label->limitLabelWidth(w - 10, MOBILE ? .42f : .36f, .1f);
            label->setPosition({w / 2, h / 2 + 1});
            node->addChild(label);
            auto btn = CCMenuItemSpriteExtra::create(node, this, menu_selector(DecoPopup::onTab));
            btn->setTag(i);
            btn->m_scaleMultiplier = 1.05f;
            btn->setPosition({13 + w / 2 + float(i % TAB_COLUMNS) * (w + 4), 234.5f - h / 2 - float(i / TAB_COLUMNS) * step});
            m_tabs->addChild(btn);
        }
        m_names = stylesIn(tab);
        if (tab == 0) m_names.push_back("");     // the own idea is one more card
        m_empty->setVisible(m_names.empty());
        // Opens where the current style is.
        size_t at = s_session.preset.empty() ? 0 : std::find(m_names.begin(), m_names.end(), s_session.preset) - m_names.begin();
        this->showPage(at < m_names.size() ? at / PER_PAGE : 0);
    }

    size_t pages() const { return std::max<size_t>(1, (m_names.size() + PER_PAGE - 1) / PER_PAGE); }

    void showPage(size_t page) {
        m_page = page;
        m_grid->removeAllChildren();
        for (size_t i = page * PER_PAGE; i < m_names.size() && i < (page + 1) * PER_PAGE; i++) {
            auto& name = m_names[i];
            bool own = name.empty();
            auto card = own
                ? this->card("Own Idea", "icon.png"_spr, false, false)
                : this->card(deco::preset(name).title, Mod::get()->expandSpriteName(fmt::format("preset-{}.png", name)), name == s_session.preset, isFavorite(name));
            auto btn = CCMenuItemSpriteExtra::create(card, this, own ? menu_selector(DecoPopup::onIdea) : menu_selector(DecoPopup::onPreset));
            size_t k = i - page * PER_PAGE;
            btn->setTag(int(i));
            btn->setPosition({middle() + (float(k % 4) - 1.5f) * (CARD_W + 5), 209 - float(k / 4) * (CARD_H + 14)});
            btn->m_scaleMultiplier = 1.06f;
            m_grid->addChild(btn);
        }
        m_pages->setString(fmt::format("{}/{}", page + 1, pages()).c_str());
        for (auto n : m_arrows) n->setVisible(pages() > 1);
        m_pages->setVisible(pages() > 1);
    }

    void onTab(CCObject* sender) {
        // Rebuilds the buttons, so not while one of them is still handling its click.
        int tab = sender->getTag();
        Loader::get()->queueInMainThread([self = Ref(this), tab] { if (self->getParent()) self->showTab(tab); });
    }
    void onPage(CCObject* sender) { this->showPage((m_page + pages() + sender->getTag()) % pages()); }

    // Styles that build shapes out of plain blocks onto the layout. Any deco style can go over them.
    void onStructure(CCObject*) { this->showTab(STRUCTURE_TAB); }

    void onTools(CCObject*) { if (auto p = make<ToolsPopup>()) p->show(); }

    // Preview picture with a border and the name below it.
    CCNode* card(std::string const& title, std::string const& image, bool selected, bool favorite) {
        auto node = CCNode::create();
        node->setContentSize({CARD_W, CARD_H + 11});
        auto box = CCDrawNode::create();
        box->drawRect(CCPoint{0, 11}, CCPoint{CARD_W, CARD_H + 11}, {.88f, .44f, .29f, 1}, 1.5f, selected ? YELLOW : BLACK);
        node->addChild(box);
        if (auto pic = CCSprite::create(image.c_str())) {
            bool icon = title == "Own Idea";
            auto size = pic->getContentSize();
            pic->setScale(icon ? 26 / size.height : CARD_W / size.width);
            pic->setPosition({CARD_W / 2, CARD_H / 2 + 11});
            node->addChild(pic);
        }
        if (favorite) {
            auto star = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
            star->setScale(.55f);
            star->setPosition({CARD_W - 7, CARD_H + 4});
            node->addChild(star);
        }
        auto label = CCLabelBMFont::create(title.c_str(), "bigFont.fnt");
        label->limitLabelWidth(CARD_W, .3f, .1f);
        label->setPosition({CARD_W / 2, 3.5f});
        if (selected) label->setColor({255, 230, 60});
        node->addChild(label);
        return node;
    }

    void onPreset(CCObject* sender) {
        Ref<DecoPopup> keep = this;
        this->onClose(nullptr);
        auto old = s_session.preset;
        s_session.preset = m_names[sender->getTag()];
        auto bar = make<PreviewBar>();
        if (bar && bar->start()) bar->show();
        else s_session.preset = old;
    }

    void onIdea(CCObject*) {
        this->onClose(nullptr);
        if (auto p = make<IdeaPopup>()) p->show();
    }

    void onShuffle(CCObject*) {
        if (!s_session.plan) return Notification::create("Pick a style first", NotificationIcon::Info)->show();
        if (decorate(*s_session.plan)) this->onClose(nullptr);
    }

    void onRemove(CCObject*) {
        auto now = LevelEditorLayer::get();
        auto text = now && editor::made(now) == editor::Made::Structure
            ? "Remove the structure <cy>Claudium</c> added? Your layout stays."
            : "Remove the decoration <cy>Claudium</c> added? Your layout and its structure stay.";
        createQuickPopup("Remove", text, "No", "Yes", [self = Ref(this)](auto, bool yes) {
            auto lel = LevelEditorLayer::get();
            if (!yes || !lel) return;
            auto n = editor::remove(lel);
            s_session.plan.reset();
            Notification::create(fmt::format("{} objects removed", n), NotificationIcon::Success)->show();
            self->onClose(nullptr);
        });
    }

    void onSettings(CCObject*) { openSettingsPopup(Mod::get()); }
};

class $modify(DecoEditorUI, EditorUI) {
    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel)) return false;
        auto menu = this->getChildByID("playback-menu");
        if (!menu) return true;
        auto spr = CCSprite::create("button.png"_spr);
        spr->setScale(36 / spr->getContentHeight());
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(DecoEditorUI::onAutoDeco));
        btn->setID("deco-button"_spr);
        menu->addChild(btn);
        m_uiItems->addObject(btn);
        menu->updateLayout();
        return true;
    }

    void onAutoDeco(CCObject*) {
        if (m_editorLayer->m_playbackMode != PlaybackMode::Not) return;
        if (auto p = make<DecoPopup>()) p->show();
    }
};
