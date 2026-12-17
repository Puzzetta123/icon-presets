#include <Geode/Geode.hpp>
#include <Geode/modify/GJGarageLayer.hpp>
#include <Geode/ui/Notification.hpp>
#include "PresetManager.hpp"
#include "PresetsPopup.hpp"

using namespace geode::prelude;

class $modify(IconPresetsGarageLayer, GJGarageLayer) {
    bool init() {
        if (!GJGarageLayer::init()) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Pulsante verde "Save" in alto a destra
        auto saveSpr = ButtonSprite::create("Save", "goldFont.fnt", "GJ_button_01.png", 0.65f);
        saveSpr->setScale(0.68f);
        auto saveBtn = CCMenuItemSpriteExtra::create(
            saveSpr, this, menu_selector(IconPresetsGarageLayer::onSavePreset)
        );

        // Pulsante verde "Presets" subito sotto "Save"
        auto openSpr = ButtonSprite::create("Presets", "goldFont.fnt", "GJ_button_01.png", 0.65f);
        openSpr->setScale(0.68f);
        auto openBtn = CCMenuItemSpriteExtra::create(
            openSpr, this, menu_selector(IconPresetsGarageLayer::onOpenPresets)
        );

        auto menu = CCMenu::create();
        menu->setID("icon-presets-menu"_spr);
        menu->addChild(saveBtn);
        menu->addChild(openBtn);

        // Centrato nello spazio libero tra il lucchetto e le statistiche a destra
        saveBtn->setPosition({0.f, 15.f});
        openBtn->setPosition({0.f, -13.f});
        menu->setPosition({winSize.width - 122.f, winSize.height - 33.f});

        this->addChild(menu, 10);

        return true;
    }

    void onSavePreset(CCObject*) {
        PresetNamePopup::create("Save Icon Preset", "", [](std::string const& name) {
            PresetManager::get()->addCurrentIconsAsPreset(name);
            Notification::create("Preset saved!", NotificationIcon::Success)->show();
        })->show();
    }

    void onOpenPresets(CCObject*) {
        PresetsPopup::create()->show();
    }
};
