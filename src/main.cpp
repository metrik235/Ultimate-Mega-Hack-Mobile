#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

// Окно Mega Hack
class MegaHackPopup : public FLAlertLayer {
public:
    void showMenu() {
        FLAlertLayer::create(
            "MEGA HACK MOBILE",
            "<cr>ULTIMATE MEGA HACK</c>\n\n"
            "<cy>GAMEPLAY</c>\n"
            "NoClip: coming soon\n"
            "Speedhack: coming soon\n"
            "Infinite Attempts: coming soon\n\n"
            "<cy>VISUALS</c>\n"
            "Hitboxes: coming soon\n"
            "Show FPS: coming soon\n"
            "No Camera Shake: coming soon\n\n"
            "<cr>Mobile Edition</c>",
            "CLOSE"
        )->show();
    }
};

// Кнопка появляется ТОЛЬКО в меню паузы
class $modify(MegaHackPauseLayer, PauseLayer) {

    void customSetup() {
        // Сначала создаём стандартное меню паузы
        PauseLayer::customSetup();

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Создаём красную кнопку
        auto sprite = ButtonSprite::create(
            "MEGA HACK",
            "goldFont.fnt",
            "GJ_button_06.png",
            0.8f
        );

        if (!sprite) {
            log::error("Mega Hack button creation failed");
            return;
        }

        sprite->setScale(0.65f);

        // Создаём отдельное меню кнопки
        auto menu = CCMenu::create();

        if (!menu) return;

        menu->setPosition(CCPointZero);

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(MegaHackPauseLayer::onMegaHack)
        );

        if (!button) return;

        // Позиция справа в меню паузы
        button->setPosition(
            ccp(winSize.width - 65.f, winSize.height - 65.f)
        );

        menu->addChild(button);

        // Добавляем кнопку в PauseLayer
        this->addChild(menu, 1000);

        log::info("Mega Hack pause button created");
    }

    // Действие при нажатии
    void onMegaHack(CCObject*) {
        FLAlertLayer::create(
            "MEGA HACK MOBILE",
            "<cr>ULTIMATE MEGA HACK</c>\n\n"
            "<cy>GAMEPLAY</c>\n"
            "NoClip: coming soon\n"
            "Speedhack: coming soon\n"
            "Infinite Attempts: coming soon\n\n"
            "<cy>VISUALS</c>\n"
            "Hitboxes: coming soon\n"
            "Show FPS: coming soon\n"
            "No Camera Shake: coming soon\n\n"
            "<cr>Mobile Edition</c>",
            "CLOSE"
        )->show();
    }
};

$on_mod(Loaded) {
    log::info("Ultimate Mega Hack Mobile loaded!");
}


