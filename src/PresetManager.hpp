#pragma once
#include <Geode/Geode.hpp>
#include <vector>
#include <string>

using namespace geode::prelude;

struct IconPreset {
    std::string name;
    int cube = 1;
    int ship = 1;
    int ball = 1;
    int bird = 1;
    int dart = 1;
    int robot = 1;
    int spider = 1;
    int swing = 1;
    int jetpack = 1;
    int color1 = 0;
    int color2 = 3;
    int colorGlow = 0;
    bool glowEnabled = false;

    // Campi extra per compatibilità con More Icons / Texture Pack Cryogen
    std::string customCube;
    std::string customShip;
    std::string customBall;
    std::string customBird;
    std::string customDart;
    std::string customRobot;
    std::string customSpider;
    std::string customSwing;
    std::string customJetpack;
};

template<>
struct matjson::Serialize<IconPreset> {
    static Result<IconPreset> fromJson(matjson::Value const& value) {
        IconPreset p;
        p.name = value["name"].asString().unwrapOr("Unnamed Preset");
        p.cube = static_cast<int>(value["cube"].asInt().unwrapOr(1));
        p.ship = static_cast<int>(value["ship"].asInt().unwrapOr(1));
        p.ball = static_cast<int>(value["ball"].asInt().unwrapOr(1));
        p.bird = static_cast<int>(value["bird"].asInt().unwrapOr(1));
        p.dart = static_cast<int>(value["dart"].asInt().unwrapOr(1));
        p.robot = static_cast<int>(value["robot"].asInt().unwrapOr(1));
        p.spider = static_cast<int>(value["spider"].asInt().unwrapOr(1));
        p.swing = static_cast<int>(value["swing"].asInt().unwrapOr(1));
        p.jetpack = static_cast<int>(value["jetpack"].asInt().unwrapOr(1));
        p.color1 = static_cast<int>(value["color1"].asInt().unwrapOr(0));
        p.color2 = static_cast<int>(value["color2"].asInt().unwrapOr(3));
        p.colorGlow = static_cast<int>(value["colorGlow"].asInt().unwrapOr(0));
        p.glowEnabled = value["glowEnabled"].asBool().unwrapOr(false);

        p.customCube = value["customCube"].asString().unwrapOr("");
        p.customShip = value["customShip"].asString().unwrapOr("");
        p.customBall = value["customBall"].asString().unwrapOr("");
        p.customBird = value["customBird"].asString().unwrapOr("");
        p.customDart = value["customDart"].asString().unwrapOr("");
        p.customRobot = value["customRobot"].asString().unwrapOr("");
        p.customSpider = value["customSpider"].asString().unwrapOr("");
        p.customSwing = value["customSwing"].asString().unwrapOr("");
        p.customJetpack = value["customJetpack"].asString().unwrapOr("");
        return Ok(p);
    }

    static matjson::Value toJson(IconPreset const& p) {
        matjson::Value obj;
        obj["name"] = p.name;
        obj["cube"] = p.cube;
        obj["ship"] = p.ship;
        obj["ball"] = p.ball;
        obj["bird"] = p.bird;
        obj["dart"] = p.dart;
        obj["robot"] = p.robot;
        obj["spider"] = p.spider;
        obj["swing"] = p.swing;
        obj["jetpack"] = p.jetpack;
        obj["color1"] = p.color1;
        obj["color2"] = p.color2;
        obj["colorGlow"] = p.colorGlow;
        obj["glowEnabled"] = p.glowEnabled;

        obj["customCube"] = p.customCube;
        obj["customShip"] = p.customShip;
        obj["customBall"] = p.customBall;
        obj["customBird"] = p.customBird;
        obj["customDart"] = p.customDart;
        obj["customRobot"] = p.customRobot;
        obj["customSpider"] = p.customSpider;
        obj["customSwing"] = p.customSwing;
        obj["customJetpack"] = p.customJetpack;
        return obj;
    }
};

class PresetManager {
protected:
    std::vector<IconPreset> m_presets;
    void saveToDisk();
    void loadFromDisk();
    IconPreset captureCurrentIcons(std::string const& name);

public:
    static PresetManager* get();

    std::vector<IconPreset>& getPresets();
    void addCurrentIconsAsPreset(std::string const& name);
    void applyPreset(size_t index);
    void overwritePreset(size_t index);
    void renamePreset(size_t index, std::string const& newName);
    void deletePreset(size_t index);
    void movePreset(size_t fromIndex, size_t toIndex);
};
