
#include "MissileFileLoader.h"
#include <fstream>
#include <nlohmann/json.hpp>
#include <Eigen/Dense>
#include <iostream>

using json = nlohmann::json;

void loadMissiles(
    MissileLoadTarget target,
    InterceptorMissileArray* arr,
    AttributeRangesManager* enemyRangesManager
) {
    std::string filePath = (target == MissileLoadTarget::InterceptorAVL)
        ? "InterceptorMissiles.json"
        : "EnemyMissiles.json";

    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Failed to open " << filePath << std::endl;
        return;
    }
    json arrJson;
    file >> arrJson;

    if (target == MissileLoadTarget::InterceptorAVL && arr) {
        for (const auto& j : arrJson) {
            auto get = [&](const std::string& key) { return j.value(key, 0.0); };
            Eigen::Vector3d position(get("Position X"), get("Position Y"), get("Position Z"));
            Eigen::Vector3d velocity(0, 0, get("Initial Speed"));
            auto missile = std::make_shared<InterceptorMissile>(
                (int)get("id"), position, velocity, get("Mass"), get("Fuel Mass"),
                get("Fuel Burn Rate"), get("Exhaust Velocity"), get("Cross Section Area"), get("Wing Area"),
                get("Angle of Attack"), get("Drag Coefficient"), get("Lift Coefficient"), get("Radar Signature"),
                get("impactRadius"), get("maxAltitude"), get("maxRange"), get("reactionTime")
            );
            arr->insert(missile);
            std::cout << "Loaded missile id: " << missile->getID() << std::endl;
        }
    }
    else if (target == MissileLoadTarget::EnemyArray && enemyRangesManager) {
        std::vector<AttributeRanges> rangesArray;
        std::vector<std::string> keys = {
           "id", "Mass", "Fuel Mass", "Fuel Burn Rate", "Exhaust Velocity",
            "Cross Section Area", "Wing Area", "Angle of Attack", "Drag Coefficient",
            "Lift Coefficient", "Radar Signature", "Initial Speed","Range"
        };
        for (const auto& j : arrJson) {
            AttributeRanges ranges;
            for (const auto& key : keys) {
                if (j.contains(key) && j[key].is_array() && j[key].size() == 2)
                    ranges.push_back(std::make_pair(j[key][0], j[key][1]));
                else if (j.contains(key))
                    ranges.push_back(std::make_pair(j[key], j[key]));
                else
                    ranges.push_back(std::make_pair(0.0, 0.0));
            }
            rangesArray.push_back(ranges);
        }
        enemyRangesManager->setRangesArray(rangesArray);
    }
}