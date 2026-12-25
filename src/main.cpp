#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

// Изменяем главное меню игры
class $modify(TestMenuLayer, MenuLayer) {
    bool init() {
        // Сначала запускаем оригинальный код меню
        if (!MenuLayer::init()) return false;

        // Создаём кнопку с готовой картинкой из игры
        auto button = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName("GJ_likeBtn_001.png"),
            this,
            menu_selector(TestMenuLayer::onTestButton)
        );
        button->setID("test-button"_spr);

        // Добавляем её в нижний ряд кнопок
        auto menu = this->getChildByID("bottom-menu");
        if (menu) {
            menu->addChild(button);
            menu->updateLayout();
        }

        return true;
    }

    // Что происходит при нажатии
    void onTestButton(CCObject*) {
        FLAlertLayer::create("Test Mod", "Hello! The mod works.", "OK")->show();
    }
};
