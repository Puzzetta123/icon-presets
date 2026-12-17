#include "PresetManager.hpp"
#include "MoreIconsAPI.hpp"

PresetManager* PresetManager::get() {
    static PresetManager instance;
    static bool loaded = false;
    if (!loaded) {
        instance.loadFromDisk();
        loaded = true;
    }
    return &instance;
}

void PresetManager::loadFromDisk() {
    m_presets = Mod::get()->getSavedValue<std::vector<IconPreset>>("saved-presets", {});
}

void PresetManager::saveToDisk() {
    Mod::get()->setSavedValue("saved-presets", m_presets);
}

std::vector<IconPreset>& PresetManager::getPresets() {
    return m_presets;
}

IconPreset PresetManager::captureCurrentIcons(std::string const& name) {
    auto gm = GameManager::sharedState();
    IconPreset p;
    p.name = name.empty() ? fmt::format("Preset {}", m_presets.size() + 1) : name;
    p.cube = gm->getPlayerFrame();
    p.ship = gm->getPlayerShip();
    p.ball = gm->getPlayerBall();
    p.bird = gm->getPlayerBird();
    p.dart = gm->getPlayerDart();
    p.robot = gm->getPlayerRobot();
    p.spider = gm->getPlayerSpider();
    p.swing = gm->getPlayerSwing();
    p.jetpack = gm->getPlayerJetpack();
    p.color1 = gm->getPlayerColor();
    p.color2 = gm->getPlayerColor2();
    p.colorGlow = gm->getPlayerGlowColor();
    p.glowEnabled = gm->getPlayerGlow();

    // Legge il nome reale delle icone personalizzate tramite l'API di More Icons
    if (more_icons::isLoaded()) {
        auto getCustomName = [](IconType type) -> std::string {
            if (auto info = more_icons::activeIcon(type, false)) {
                return info->getName();
            }
            return "";
        };

        p.customCube = getCustomName(IconType::Cube);
        p.customShip = getCustomName(IconType::Ship);
        p.customBall = getCustomName(IconType::Ball);
        p.customBird = getCustomName(IconType::Ufo);
        p.customDart = getCustomName(IconType::Wave);
        p.customRobot = getCustomName(IconType::Robot);
        p.customSpider = getCustomName(IconType::Spider);
        p.customSwing = getCustomName(IconType::Swing);
        p.customJetpack = getCustomName(IconType::Jetpack);
    }

    return p;
}

void PresetManager::addCurrentIconsAsPreset(std::string const& name) {
    m_presets.push_back(captureCurrentIcons(name));
    saveToDisk();
}

void PresetManager::applyPreset(size_t index) {
    if (index >= m_presets.size()) return;
    auto const& p = m_presets[index];
    auto gm = GameManager::sharedState();

    gm->setPlayerFrame(p.cube);
    gm->setPlayerShip(p.ship);
    gm->setPlayerBall(p.ball);
    gm->setPlayerBird(p.bird);
    gm->setPlayerDart(p.dart);
    gm->setPlayerRobot(p.robot);
    gm->setPlayerSpider(p.spider);
    gm->setPlayerSwing(p.swing);
    gm->setPlayerJetpack(p.jetpack);
    gm->setPlayerColor(p.color1);
    gm->setPlayerColor2(p.color2);
    gm->setPlayerColor3(p.colorGlow);
    gm->setPlayerGlow(p.glowEnabled);

    // Applica (o rimuove se vanilla) le icone extra tramite l'API di More Icons
    if (more_icons::isLoaded()) {
        auto applyCustom = [](IconType type, std::string const& customName) {
            IconInfo* info = customName.empty() ? nullptr : more_icons::getIcon(customName, type);
            more_icons::setIcon(info, type, false);
        };

        applyCustom(IconType::Cube, p.customCube);
        applyCustom(IconType::Ship, p.customShip);
        applyCustom(IconType::Ball, p.customBall);
        applyCustom(IconType::Ufo, p.customBird);
        applyCustom(IconType::Wave, p.customDart);
        applyCustom(IconType::Robot, p.customRobot);
        applyCustom(IconType::Spider, p.customSpider);
        applyCustom(IconType::Swing, p.customSwing);
        applyCustom(IconType::Jetpack, p.customJetpack);
    }

    // Aggiorna visivamente l'anteprima del personaggio e la griglia nel Garage
    if (auto garage = CCScene::get()->getChildByType<GJGarageLayer>(0)) {
        auto iconType = gm->m_playerIconType;
        garage->selectTab(iconType);

        if (garage->m_playerObject) {
            int id = p.cube;
            std::string const* customName = &p.customCube;
            switch (iconType) {
                case IconType::Ship: id = p.ship; customName = &p.customShip; break;
                case IconType::Ball: id = p.ball; customName = &p.customBall; break;
                case IconType::Ufo: id = p.bird; customName = &p.customBird; break;
                case IconType::Wave: id = p.dart; customName = &p.customDart; break;
                case IconType::Robot: id = p.robot; customName = &p.customRobot; break;
                case IconType::Spider: id = p.spider; customName = &p.customSpider; break;
                case IconType::Swing: id = p.swing; customName = &p.customSwing; break;
                case IconType::Jetpack: id = p.jetpack; customName = &p.customJetpack; break;
                default: id = p.cube; customName = &p.customCube; break;
            }

            garage->m_playerObject->updatePlayerFrame(id, iconType);
            if (more_icons::isLoaded()) {
                IconInfo* info = customName->empty() ? nullptr : more_icons::getIcon(*customName, iconType);
                more_icons::updateSimplePlayer(garage->m_playerObject, info);
            }

            garage->m_playerObject->setColor(gm->colorForIdx(p.color1));
            garage->m_playerObject->setSecondColor(gm->colorForIdx(p.color2));
            if (p.glowEnabled) {
                garage->m_playerObject->setGlowOutline(gm->colorForIdx(p.colorGlow));
            } else {
                garage->m_playerObject->disableGlowOutline();
            }
            garage->m_playerObject->updateColors();
        }
        garage->updatePlayerColors();
    }
}

void PresetManager::overwritePreset(size_t index) {
    if (index >= m_presets.size()) return;
    std::string oldName = m_presets[index].name;
    m_presets[index] = captureCurrentIcons(oldName);
    saveToDisk();
}

void PresetManager::renamePreset(size_t index, std::string const& newName) {
    if (index >= m_presets.size() || newName.empty()) return;
    m_presets[index].name = newName;
    saveToDisk();
}

void PresetManager::deletePreset(size_t index) {
    if (index >= m_presets.size()) return;
    m_presets.erase(m_presets.begin() + index);
    saveToDisk();
}

void PresetManager::movePreset(size_t fromIndex, size_t toIndex) {
    if (fromIndex >= m_presets.size() || toIndex >= m_presets.size() || fromIndex == toIndex) return;
    auto item = m_presets[fromIndex];
    m_presets.erase(m_presets.begin() + fromIndex);
    m_presets.insert(m_presets.begin() + toIndex, item);
    saveToDisk();
}
