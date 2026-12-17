#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <Geode/ui/TextInput.hpp>
#include "PresetManager.hpp"

using namespace geode::prelude;

// Popup per dare o modificare il nome a un preset
class PresetNamePopup : public geode::Popup {
protected:
    TextInput* m_input = nullptr;
    std::function<void(std::string const&)> m_callback;

    bool init(std::string const& title, std::string const& defaultText, std::function<void(std::string const&)> callback);
    void onConfirm(CCObject*);

public:
    static PresetNamePopup* create(std::string const& title, std::string const& defaultText, std::function<void(std::string const&)> callback);
};

// Popup principale "Your Presets"
class PresetsPopup : public geode::Popup {
protected:
    ScrollLayer* m_scrollLayer = nullptr;
    CCLabelBMFont* m_emptyLabel = nullptr;

    bool init();
    void refreshList();
    CCNode* createPresetRow(size_t index, IconPreset const& preset, float width);

    void onApply(CCObject* sender);
    void onOverwrite(CCObject* sender);
    void onRename(CCObject* sender);
    void onDelete(CCObject* sender);
    void onMoveUp(CCObject* sender);
    void onMoveDown(CCObject* sender);
    void onAddNew(CCObject* sender);

public:
    static PresetsPopup* create();
};
