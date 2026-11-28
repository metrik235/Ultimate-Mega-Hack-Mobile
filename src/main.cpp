#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class MHButton : public cocos2d::CCLayer {
protected:
    cocos2d::CCDrawNode* m_circle = nullptr;
    cocos2d::CCLabelBMFont* m_label = nullptr;

    cocos2d::CCPoint m_touchStart;
    cocos2d::CCPoint m_buttonStart;
    bool m_dragging = false;
    bool m_moved = false;

    bool init() {
        if (!CCLayer::init())
            return false;

        this->setContentSize({54.f, 54.f});
        this->setTouchEnabled(true);
        this->setTouchMode(kCCTouchesOneByOne);
        this->setTouchPriority(-500);

        m_circle = cocos2d::CCDrawNode::create();
        if (!m_circle)
            return false;

        this->addChild(m_circle, 1);

        // Красное внешнее кольцо
        m_circle->drawCircle(
            {27.f, 27.f},
            26.f,
            0.f,
            64,
            false,
            4.f,
            cocos2d::ccc4f(1.f, 0.05f, 0.05f, 1.f)
        );

        // Чёрная внутренняя часть
        m_circle->drawSolidCircle(
            {27.f, 27.f},
            22.f,
            0.f,
            64,
            cocos2d::ccc4f(0.04f, 0.04f, 0.04f, 1.f)
        );

        m_label = cocos2d::CCLabelBMFont::create(
            "MH",
            "bigFont.fnt"
        );

        if (m_label) {
            m_label->setScale(0.48f);
            m_label->setPosition({27.f, 27.f});
            this->addChild(m_label, 2);
        }

        auto winSize = cocos2d::CCDirector::sharedDirector()->getWinSize();

        this->setPosition({
            winSize.width - 45.f,
            winSize.height * 0.5f
        });

        this->setZOrder(10000);

        return true;
    }

    void openMenu() {
        FLAlertLayer::create(
            "Mega Hack Mobile",
            "Mega Hack menu is working!",
            "OK"
        )->show();
    }

    bool ccTouchBegan(
        cocos2d::CCTouch* touch,
        cocos2d::CCEvent* event
    ) override {
        auto point = this->convertTouchToNodeSpace(touch);

        if (point.x < 0.f || point.y < 0.f ||
            point.x > 54.f || point.y > 54.f) {
            return false;
        }

        m_dragging = true;
        m_moved = false;
        m_touchStart = touch->getLocation();
        m_buttonStart = this->getPosition();

        return true;
    }

    void ccTouchMoved(
        cocos2d::CCTouch* touch,
        cocos2d::CCEvent* event
    ) override {
        if (!m_dragging)
            return;

        auto current = touch->getLocation();

        float dx = current.x - m_touchStart.x;
        float dy = current.y - m_touchStart.y;

        if (std::abs(dx) > 5.f || std::abs(dy) > 5.f)
            m_moved = true;

        if (!m_moved)
            return;

        auto winSize = cocos2d::CCDirector::sharedDirector()->getWinSize();

        float x = m_buttonStart.x + dx;
        float y = m_buttonStart.y + dy;

        x = std::max(27.f, std::min(x, winSize.width - 27.f));
        y = std::max(27.f, std::min(y, winSize.height - 27.f));

        this->setPosition({x, y});
    }

    void ccTouchEnded(
        cocos2d::CCTouch* touch,
        cocos2d::CCEvent* event
    ) override {
        if (!m_dragging)
            return;

        m_dragging = false;

        if (!m_moved)
            openMenu();
    }

    void ccTouchCancelled(
        cocos2d::CCTouch* touch,
        cocos2d::CCEvent* event
    ) override {
        m_dragging = false;
    }

public:
    static MHButton* create() {
        auto ret = new MHButton();

        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }

        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

// Главное меню
class $modify(MegaHackMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        auto button = MHButton::create();

        if (button) {button->setID("mh-floating-button-menu");
            this->addChild(button, 10000);
        }

        return true;
    }
};

// Меню паузы
class $modify(MegaHackPause, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto button = MHButton::create();

        if (button) {button->setID("mh-floating-button-menu");
            this->addChild(button, 10000);
        }

        return true;
    }
};

// Меню паузы
class $modify(MegaHackPause, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto button = MHButton::create();

        if (button) {
            button->setID("mh-floating-button-pause");
            this->addChild(button, 10000);
        }
    }
};

// Редактор уровней
class $modify(MegaHackEditor, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto button = MHButton::create();

        if (button) {
            button->setID("mh-floating-button-editor");
            this->addChild(button, 10000);
        }

        return true;
    }
};


