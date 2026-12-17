#include "PresetsPopup.hpp"
#include "MoreIconsAPI.hpp"
#include <Geode/ui/Notification.hpp>
#include <Geode/ui/BasedButtonSprite.hpp>

// Helper sicuro per creare sprite con fallback automatico (zero rischi di crash)
static CCNode* createSafeIconSprite(char const* frameName, char const* fallbackLabel, float scale) {
    if (CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frameName)) {
        auto spr = CCSprite::createWithSpriteFrameName(frameName);
        spr->setScale(scale);
        return spr;
    }
    auto btnSpr = ButtonSprite::create(fallbackLabel, "goldFont.fnt", "GJ_button_04.png", 0.6f);
    btnSpr->setScale(0.45f);
    return btnSpr;
}

// Pulsante circolare blu in stile GD con vera matita per rinominare il preset
static CCNode* createPencilButton() {
    auto container = CCNode::create();
    container->setContentSize({24.f, 24.f});
    container->setAnchorPoint({0.5f, 0.5f});

    auto draw = CCDrawNode::create();
    draw->setPosition({12.f, 12.f});
    draw->setRotation(-45.f);

    // Punta in legno
    CCPoint cone[3] = { ccp(-10.f, 0.f), ccp(-4.f, -3.5f), ccp(-4.f, 3.5f) };
    draw->drawPolygon(cone, 3, ccc4f(1.f, 0.89f, 0.70f, 1.f), 0.6f, ccc4f(0.15f, 0.15f, 0.15f, 0.9f));

    // Mina scura
    CCPoint lead[3] = { ccp(-10.f, 0.f), ccp(-7.5f, -1.5f), ccp(-7.5f, 1.5f) };
    draw->drawPolygon(lead, 3, ccc4f(0.15f, 0.15f, 0.15f, 1.f), 0.f, ccc4f(0.f, 0.f, 0.f, 0.f));

    // Corpo giallo della matita
    CCPoint body[4] = { ccp(-4.f, -3.5f), ccp(5.f, -3.5f), ccp(5.f, 3.5f), ccp(-4.f, 3.5f) };
    draw->drawPolygon(body, 4, ccc4f(1.f, 0.82f, 0.18f, 1.f), 0.6f, ccc4f(0.15f, 0.15f, 0.15f, 0.9f));

    // Riflesso chiaro centrale
    CCPoint stripe[4] = { ccp(-4.f, -1.1f), ccp(5.f, -1.1f), ccp(5.f, 1.1f), ccp(-4.f, 1.1f) };
    draw->drawPolygon(stripe, 4, ccc4f(1.f, 0.92f, 0.50f, 1.f), 0.f, ccc4f(0.f, 0.f, 0.f, 0.f));

    // Fascetta metallica
    CCPoint ferrule[4] = { ccp(5.f, -3.5f), ccp(7.5f, -3.5f), ccp(7.5f, 3.5f), ccp(5.f, 3.5f) };
    draw->drawPolygon(ferrule, 4, ccc4f(0.82f, 0.84f, 0.88f, 1.f), 0.6f, ccc4f(0.15f, 0.15f, 0.15f, 0.9f));

    // Gomma rosa
    CCPoint eraser[4] = { ccp(7.5f, -3.5f), ccp(10.5f, -3.5f), ccp(10.5f, 3.5f), ccp(7.5f, 3.5f) };
    draw->drawPolygon(eraser, 4, ccc4f(0.98f, 0.48f, 0.56f, 1.f), 0.6f, ccc4f(0.15f, 0.15f, 0.15f, 0.9f));

    container->addChild(draw);

    auto btnSpr = CircleButtonSprite::create(container, CircleBaseColor::Blue, CircleBaseSize::Small);
    btnSpr->setScale(0.75f);
    return btnSpr;
}

// --- PresetNamePopup ---
bool PresetNamePopup::init(std::string const& title, std::string const& defaultText, std::function<void(std::string const&)> callback) {
    if (!Popup::init(280.f, 150.f)) return false;

    m_callback = std::move(callback);
    this->setTitle(title);

    auto winSize = m_mainLayer->getContentSize();

    m_input = TextInput::create(220.f, "Preset Name...", "bigFont.fnt");
    m_input->setPosition({winSize.width / 2.f, winSize.height / 2.f + 8.f});
    m_input->setMaxCharCount(24);
    if (!defaultText.empty()) {
        m_input->setString(defaultText);
    }
    m_mainLayer->addChild(m_input);

    auto btnSpr = ButtonSprite::create("Confirm", "goldFont.fnt", "GJ_button_01.png", 0.8f);
    auto btn = CCMenuItemSpriteExtra::create(btnSpr, this, menu_selector(PresetNamePopup::onConfirm));

    auto menu = CCMenu::createWithItem(btn);
    menu->setPosition({winSize.width / 2.f, 32.f});
    m_mainLayer->addChild(menu);

    return true;
}

void PresetNamePopup::onConfirm(CCObject*) {
    if (m_callback && m_input) {
        m_callback(m_input->getString());
    }
    this->onClose(nullptr);
}

PresetNamePopup* PresetNamePopup::create(std::string const& title, std::string const& defaultText, std::function<void(std::string const&)> callback) {
    auto ret = new PresetNamePopup();
    if (ret && ret->init(title, defaultText, std::move(callback))) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

// --- PresetsPopup ---
bool PresetsPopup::init() {
    if (!Popup::init(420.f, 270.f)) return false;

    this->setTitle("Your Presets");
    auto winSize = m_mainLayer->getContentSize();

    // Riquadro scuro interno per la lista scorrevole
    auto listBg = CCScale9Sprite::create("square02b_001.png");
    listBg->setColor({0, 0, 0});
    listBg->setOpacity(95);
    listBg->setContentSize({380.f, 200.f});
    listBg->setPosition({winSize.width / 2.f, winSize.height / 2.f - 4.f});
    m_mainLayer->addChild(listBg, 0);

    // Centra esattamente la ScrollLayer dentro listBg (fix ancoraggio Geode 6.1.0)
    m_scrollLayer = ScrollLayer::create({374.f, 194.f});
    m_scrollLayer->ignoreAnchorPointForPosition(false);
    m_scrollLayer->setAnchorPoint({0.5f, 0.5f});
    m_scrollLayer->setPosition({winSize.width / 2.f, winSize.height / 2.f - 4.f});
    m_scrollLayer->m_contentLayer->ignoreAnchorPointForPosition(false);
    m_scrollLayer->m_contentLayer->setAnchorPoint({0.f, 0.f});
    m_scrollLayer->m_contentLayer->setPositionX(0.f);
    m_mainLayer->addChild(m_scrollLayer, 1);

    m_emptyLabel = CCLabelBMFont::create("No presets saved yet!", "goldFont.fnt");
    m_emptyLabel->setScale(0.65f);
    m_emptyLabel->setPosition({winSize.width / 2.f, winSize.height / 2.f - 4.f});
    m_mainLayer->addChild(m_emptyLabel, 2);

    // Pulsante "+" in basso a destra per aggiungere subito un nuovo preset
    auto addSpr = createSafeIconSprite("GJ_plusBtn_001.png", "+", 0.72f);
    auto addBtn = CCMenuItemSpriteExtra::create(addSpr, this, menu_selector(PresetsPopup::onAddNew));
    auto bottomMenu = CCMenu::createWithItem(addBtn);
    bottomMenu->setPosition({winSize.width - 26.f, 24.f});
    m_mainLayer->addChild(bottomMenu, 3);

    refreshList();
    return true;
}

void PresetsPopup::refreshList() {
    auto& presets = PresetManager::get()->getPresets();
    m_scrollLayer->m_contentLayer->removeAllChildren();

    m_emptyLabel->setVisible(presets.empty());

    float rowHeight = 60.f;
    float gap = 5.f;
    float width = m_scrollLayer->getContentWidth();
    float totalHeight = std::max(
        m_scrollLayer->getContentHeight(),
        static_cast<float>(presets.size()) * (rowHeight + gap) + gap
    );

    m_scrollLayer->m_contentLayer->setContentSize({width, totalHeight});

    for (size_t i = 0; i < presets.size(); ++i) {
        auto row = createPresetRow(i, presets[i], width - 8.f);
        float yPos = totalHeight - gap - static_cast<float>(i + 1) * rowHeight - static_cast<float>(i) * gap;
        row->setPosition({4.f, yPos});
        m_scrollLayer->m_contentLayer->addChild(row);
    }

    m_scrollLayer->m_contentLayer->setPositionX(0.f);
    m_scrollLayer->moveToTop();
}

CCNode* PresetsPopup::createPresetRow(size_t index, IconPreset const& preset, float width) {
    float height = 60.f;
    auto node = CCNode::create();
    node->setContentSize({width, height});

    auto bg = CCScale9Sprite::create("GJ_square01.png");
    bg->setContentSize({width, height});
    bg->setPosition({width / 2.f, height / 2.f});
    node->addChild(bg);

    // 1. Nome del preset in alto a sinistra
    auto nameLabel = CCLabelBMFont::create(preset.name.c_str(), "goldFont.fnt");
    nameLabel->setAnchorPoint({0.f, 0.5f});
    nameLabel->setPosition({12.f, height - 15.f});
    nameLabel->limitLabelWidth(190.f, 0.55f, 0.30f);
    node->addChild(nameLabel);

    // 2. Tutte e 9 le icone del preset (vanilla o custom di More Icons / Cryogen)
    auto gm = GameManager::sharedState();
    auto col1 = gm->colorForIdx(preset.color1);
    auto col2 = gm->colorForIdx(preset.color2);
    auto glowCol = gm->colorForIdx(preset.colorGlow);
    bool moreIconsLoaded = more_icons::isLoaded();

    struct PreviewIcon {
        int vanillaId;
        IconType type;
        std::string_view customName;
    };

    std::vector<PreviewIcon> icons = {
        {preset.cube, IconType::Cube, preset.customCube},
        {preset.ship, IconType::Ship, preset.customShip},
        {preset.ball, IconType::Ball, preset.customBall},
        {preset.bird, IconType::Ufo, preset.customBird},
        {preset.dart, IconType::Wave, preset.customDart},
        {preset.robot, IconType::Robot, preset.customRobot},
        {preset.spider, IconType::Spider, preset.customSpider},
        {preset.swing, IconType::Swing, preset.customSwing},
        {preset.jetpack, IconType::Jetpack, preset.customJetpack}
    };

    float startX = 22.f;
    float spacing = 21.5f;
    for (size_t k = 0; k < icons.size(); ++k) {
        auto player = SimplePlayer::create(icons[k].vanillaId);
        player->updatePlayerFrame(icons[k].vanillaId, icons[k].type);

        // Se l'icona è personalizzata di More Icons / Cryogen, sostituisce la sprite con quella reale
        if (moreIconsLoaded && !icons[k].customName.empty()) {
            if (auto info = more_icons::getIcon(icons[k].customName, icons[k].type)) {
                more_icons::updateSimplePlayer(player, info);
            }
        }

        player->setColor(col1);
        player->setSecondColor(col2);
        if (preset.glowEnabled) {
            player->setGlowOutline(glowCol);
        } else {
            player->disableGlowOutline();
        }
        player->updateColors();
        player->setScale(0.50f);
        player->setPosition({startX + static_cast<float>(k) * spacing, 21.f});
        node->addChild(player);
    }

    // 3. Pulsanti sulla destra: Sposta Su/Giù, Applica, Aggiorna icone, Matita (Rinomina), Cestino (Elimina)
    auto menu = CCMenu::create();
    menu->setPosition({0.f, 0.f});
    node->addChild(menu);

    // Frecce Su / Giù per spostare il preset
    auto upSpr = createSafeIconSprite("edit_upBtn_001.png", "^", 0.65f);
    auto upBtn = CCMenuItemSpriteExtra::create(upSpr, this, menu_selector(PresetsPopup::onMoveUp));
    upBtn->setTag(static_cast<int>(index));
    upBtn->setPosition({width - 144.f, height / 2.f + 11.f});
    upBtn->setEnabled(index > 0);
    if (index == 0) upBtn->setOpacity(100);
    menu->addChild(upBtn);

    auto downSpr = createSafeIconSprite("edit_downBtn_001.png", "v", 0.65f);
    auto downBtn = CCMenuItemSpriteExtra::create(downSpr, this, menu_selector(PresetsPopup::onMoveDown));
    downBtn->setTag(static_cast<int>(index));
    downBtn->setPosition({width - 144.f, height / 2.f - 11.f});
    bool isLast = (index + 1 >= PresetManager::get()->getPresets().size());
    downBtn->setEnabled(!isLast);
    if (isLast) downBtn->setOpacity(100);
    menu->addChild(downBtn);

    // Pulsante Applica preset (spunta verde)
    auto applySpr = createSafeIconSprite("GJ_completesIcon_001.png", "Use", 0.85f);
    auto applyBtn = CCMenuItemSpriteExtra::create(applySpr, this, menu_selector(PresetsPopup::onApply));
    applyBtn->setTag(static_cast<int>(index));
    applyBtn->setPosition({width - 112.f, height / 2.f});
    menu->addChild(applyBtn);

    // Pulsante Aggiorna preset con le icone attualmente equipaggiate
    auto updateSpr = createSafeIconSprite("GJ_replayBtn_001.png", "Sync", 0.45f);
    auto updateBtn = CCMenuItemSpriteExtra::create(updateSpr, this, menu_selector(PresetsPopup::onOverwrite));
    updateBtn->setTag(static_cast<int>(index));
    updateBtn->setPosition({width - 80.f, height / 2.f});
    menu->addChild(updateBtn);

    // Pulsante Matita per rinominare il preset
    auto editSpr = createPencilButton();
    auto editBtn = CCMenuItemSpriteExtra::create(editSpr, this, menu_selector(PresetsPopup::onRename));
    editBtn->setTag(static_cast<int>(index));
    editBtn->setPosition({width - 48.f, height / 2.f});
    menu->addChild(editBtn);

    // Pulsante Cestino per eliminare il preset (con popup di conferma)
    auto delSpr = createSafeIconSprite("GJ_trashBtn_001.png", "Del", 0.68f);
    auto delBtn = CCMenuItemSpriteExtra::create(delSpr, this, menu_selector(PresetsPopup::onDelete));
    delBtn->setTag(static_cast<int>(index));
    delBtn->setPosition({width - 18.f, height / 2.f});
    menu->addChild(delBtn);

    return node;
}

void PresetsPopup::onApply(CCObject* sender) {
    size_t idx = static_cast<size_t>(sender->getTag());
    PresetManager::get()->applyPreset(idx);
    Notification::create("Preset applied!", NotificationIcon::Success)->show();
    this->onClose(nullptr);
}

void PresetsPopup::onOverwrite(CCObject* sender) {
    size_t idx = static_cast<size_t>(sender->getTag());
    auto name = PresetManager::get()->getPresets()[idx].name;
    geode::createQuickPopup(
        "Update Preset",
        fmt::format("Overwrite <cy>{}</c> with your currently equipped icons?", name),
        "Cancel", "Overwrite",
        [this, idx](auto, bool btn2) {
            if (btn2) {
                PresetManager::get()->overwritePreset(idx);
                this->refreshList();
                Notification::create("Preset updated!", NotificationIcon::Success)->show();
            }
        }
    );
}

void PresetsPopup::onRename(CCObject* sender) {
    size_t idx = static_cast<size_t>(sender->getTag());
    auto currentName = PresetManager::get()->getPresets()[idx].name;
    PresetNamePopup::create("Rename Preset", currentName, [this, idx](std::string const& newName) {
        if (!newName.empty()) {
            PresetManager::get()->renamePreset(idx, newName);
            this->refreshList();
        }
    })->show();
}

void PresetsPopup::onDelete(CCObject* sender) {
    size_t idx = static_cast<size_t>(sender->getTag());
    auto name = PresetManager::get()->getPresets()[idx].name;
    geode::createQuickPopup(
        "Delete Preset",
        fmt::format("Are you sure you want to delete <cr>{}</c>?", name),
        "Cancel", "Delete",
        [this, idx](auto, bool btn2) {
            if (btn2) {
                PresetManager::get()->deletePreset(idx);
                this->refreshList();
                Notification::create("Preset deleted!", NotificationIcon::Info)->show();
            }
        }
    );
}

void PresetsPopup::onMoveUp(CCObject* sender) {
    size_t idx = static_cast<size_t>(sender->getTag());
    if (idx > 0) {
        PresetManager::get()->movePreset(idx, idx - 1);
        refreshList();
    }
}

void PresetsPopup::onMoveDown(CCObject* sender) {
    size_t idx = static_cast<size_t>(sender->getTag());
    PresetManager::get()->movePreset(idx, idx + 1);
    refreshList();
}

void PresetsPopup::onAddNew(CCObject*) {
    PresetNamePopup::create("New Preset", "", [this](std::string const& name) {
        PresetManager::get()->addCurrentIconsAsPreset(name);
        this->refreshList();
        Notification::create("Preset saved! coglione", NotificationIcon::Success)->show();
    })->show();
}

PresetsPopup* PresetsPopup::create() {
    auto ret = new PresetsPopup();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}
