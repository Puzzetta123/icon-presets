#include "PresetManager.hpp"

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

    // Se è presente la mod More Icons (usata da molti pack come Cryogen), salva anche gli ID testuali
    if (auto moreIcons = Loader::get()->getLoadedMod("hiimjustin000.more_icons")) {
        p.customCube = moreIcons->getSavedValue<std::string>("icon-cube", "");
        p.customShip = moreIcons->getSavedValue<std::string>("icon-ship", "");
        p.customBall = moreIcons->getSavedValue<std::string>("icon-ball", "");
        p.customBird = moreIcons->getSavedValue<std::string>("icon-ufo", "");
        p.customDart = moreIcons->getSavedValue<std::string>("icon-wave", "");
        p.customRobot = moreIcons->getSavedValue<std::string>("icon-robot", "");
        p.customSpider = moreIcons->getSavedValue<std::string>("icon-spider", "");
        p.customSwing = moreIcons->getSavedValue<std::string>("icon-swing", "");
        p.customJetpack = moreIcons->getSavedValue<std::string>("icon-jetpack", "");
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
    gm->setPlayerGlowColor(p.colorGlow);
    gm->setPlayerGlow(p.glowEnabled);

    if (auto moreIcons = Loader::get()->getLoadedMod("hiimjustin000.more_icons")) {
        moreIcons->setSavedValue("icon-cube", p.customCube);
        moreIcons->setSavedValue("icon-ship", p.customShip);
        moreIcons->setSavedValue("icon-ball", p.customBall);
        moreIcons->setSavedValue("icon-ufo", p.customBird);
        moreIcons->setSavedValue("icon-wave", p.customDart);
        moreIcons->setSavedValue("icon-robot", p.customRobot);
        moreIcons->setSavedValue("icon-spider", p.customSpider);
        moreIcons->setSavedValue("icon-swing", p.customSwing);
        moreIcons->setSavedValue("icon-jetpack", p.customJetpack);
    }

    // Aggiorna visivamente l'anteprima del giocatore e la griglia nel Garage
    if (auto garage = CCScene::get()->getChildByType<GJGarageLayer>(0)) {
        auto iconType = gm->m_playerIconType;
        if (garage->m_playerObject) {
            int id = p.cube;
            switch (iconType) {
                case IconType::Ship: id = p.ship; break;
                case IconType::Ball: id = p.ball; break;
                case IconType::Ufo: id = p.bird; break;
                case IconType::Wave: id = p.dart; break;
                case IconType::Robot: id = p.robot; break;
                case IconType::Spider: id = p.spider; break;
                case IconType::Swing: id = p.swing; break;
                case IconType::Jetpack: id = p.jetpack; break;
                default: id = p.cube; break;
            }
            garage->m_playerObject->updatePlayerFrame(id, iconType);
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
        garage->selectTab(iconType);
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
