#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/Popup.hpp>

using namespace geode::prelude;

// UI prototype. Gameplay effects are not implemented in this milestone.
class MegaHackPopup : public Popup {
protected:
    bool init() override {
        if (!Popup::init(360.f, 270.f)) return false;
        m_noElasticity = true;
        setTitle("MEGA HACK MOBILE");

        auto addSection = [this](char const* title, float x, float y) {
            auto label = CCLabelBMFont::create(title, "goldFont.fnt");
            label->setScale(.48f);
            m_mainLayer->addChildAtPosition(label, Anchor::Center, ccp(x, y));
        };

        auto addOption = [this](char const* title, int tag, float x, float y) {
            auto label = CCLabelBMFont::create(title, "bigFont.fnt");
            label->setAnchorPoint(ccp(0.f, .5f));
            label->setScale(.38f);
            m_mainLayer->addChildAtPosition(label, Anchor::Center, ccp(x, y));

            auto offSprite = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
            auto onSprite = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
            if (!offSprite || !onSprite) return;

            auto toggle = CCMenuItemToggler::create(
                offSprite, onSprite, this, menu_selector(MegaHackPopup::onOptionToggled)
            );
            toggle->setTag(tag);
            toggle->setScale(.72f);
            m_buttonMenu->addChildAtPosition(toggle, Anchor::Center, ccp(x + 112.f, y));
        };

        addSection("GAMEPLAY CHEATS", -85.f, 91.f);
        addOption("NoClip", 1, -130.f, 62.f);
        addOption("Infinite Attempts", 2, -130.f, 30.f);
        addOption("No Death Effect", 3, -130.f, -2.f);
        addOption("Freeze Player", 4, -130.f, -34.f);
        addOption("No Particles", 5, -130.f, -66.f);

        addSection("VISUALS", 105.f, 91.f);
        addOption("Hitboxes", 6, 65.f, 62.f);
        addOption("Show FPS", 7, 65.f, 30.f);
        addOption("Show Progress", 8, 65.f, -2.f);
        addOption("No Camera Shake", 9, 65.f, -34.f);
        addOption("Show Trajectory", 10, 65.f, -66.f);

        auto note = CCLabelBMFont::create(
            "Speedhack and more options are coming next", "bigFont.fnt"
        );
        note->setScale(.30f);
        m_mainLayer->addChildAtPosition(note, Anchor::Bottom, ccp(0.f, 7.f));
        return true;
    }

    void onOptionToggled(CCObject* sender) {
        auto toggle = static_cast<CCMenuItemToggler*>(sender);
        log::info("UI option {} changed to {}. Gameplay implementation is pending.",
            toggle->getTag(), toggle->isToggled() ? "ON" : "OFF");
    }

public:
    static MegaHackPopup* create() {
        auto ret = new MegaHackPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(MegaHackMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        auto menu = this->getChildByID("main-menu");
        if (!menu) return true;

        auto sprite = ButtonSprite::create(
            "MEGA HACK", "goldFont.fnt", "GJ_button_05.png", .8f
        );
        sprite->setScale(.65f);
        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(MegaHackMenuLayer::onMegaHack)
        );
        menu->addChild(button);
        menu->updateLayout();
        return true;
    }

    void onMegaHack(CCObject*) {
        MegaHackPopup::create()->show();
    }
};

$on_mod(Loaded) {
    log::info("Ultimate Mega Hack Mobile menu loaded.");
}

