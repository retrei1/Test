#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(SwitcherLayer, PlayLayer) {
    struct Fields {
        std::vector<StartPosObject*> positions;
        int index = 0; // 0 = начало уровня
        CCLabelBMFont* label = nullptr;
    };

    // Запоминаем все старт-посы при загрузке уровня
    void addObject(GameObject* object) {
        PlayLayer::addObject(object);
        if (object->m_objectID == 31) {
            m_fields->positions.push_back(static_cast<StartPosObject*>(object));
        }
    }

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        auto& list = m_fields->positions;
        if (list.empty()) return;

        // Сортируем слева направо
        std::sort(list.begin(), list.end(), [](StartPosObject* a, StartPosObject* b) {
            return a->getPositionX() < b->getPositionX();
        });
        for (int i = 0; i < static_cast<int>(list.size()); i++) {
            if (list[i] == m_startPosObject) m_fields->index = i + 1;
        }

        auto mod = Mod::get();
        auto opacity = static_cast<GLubyte>(mod->getSettingValue<int64_t>("opacity"));
        auto scale = static_cast<float>(mod->getSettingValue<double>("scale"));
        auto x = mod->getSettingValue<int64_t>("pos-x") / 100.f;
        auto y = mod->getSettingValue<int64_t>("pos-y") / 100.f;
        auto winSize = CCDirector::get()->getWinSize();

        auto menu = CCMenu::create();
        menu->setContentSize({0.f, 0.f});
        menu->setPosition({winSize.width * x, winSize.height * y});
        menu->setScale(scale);

        auto makeArrow = [&](bool right, SEL_MenuHandler callback) {
            auto sprite = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
            sprite->setFlipX(right);
            sprite->setScale(0.6f);
            sprite->setOpacity(opacity);
            auto button = CCMenuItemSpriteExtra::create(sprite, this, callback);
            button->setPosition({right ? 45.f : -45.f, 0.f});
            menu->addChild(button);
        };
        makeArrow(false, menu_selector(SwitcherLayer::onPrevious));
        makeArrow(true, menu_selector(SwitcherLayer::onNext));

        auto label = CCLabelBMFont::create("", "bigFont.fnt");
        label->setScale(0.4f);
        label->setOpacity(opacity);
        menu->addChild(label);
        m_fields->label = label;
        updateLabel();

        m_uiLayer->addChild(menu, 100);
    }

    void updateLabel() {
        auto text = fmt::format("{}/{}", m_fields->index, m_fields->positions.size());
        m_fields->label->setString(text.c_str());
    }

    void switchBy(int step) {
        int count = static_cast<int>(m_fields->positions.size()) + 1;
        m_fields->index = (m_fields->index + step + count) % count;

        auto target = m_fields->index == 0 ? nullptr : m_fields->positions[m_fields->index - 1];
        if (m_isPracticeMode) this->removeAllCheckpoints();
        this->setStartPosObject(target);
        this->resetLevel();
        this->startMusic();
        updateLabel();
    }

    void onPrevious(CCObject*) { switchBy(-1); }
    void onNext(CCObject*) { switchBy(1); }
};
