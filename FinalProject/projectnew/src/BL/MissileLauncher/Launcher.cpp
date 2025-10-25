#include "Launcher.h"
#include <iostream>
#include "Missile.h"
#include "MissileData.h"
#include "../Utils/MissileUtils.h"
#include "../interceptionSystem/MissileTracker.h"
void Launcher::launchMissile(HashTableOfObject &hashTableLauncher, int &missileIdCounter)
{
    auto missile = createMissile(&enemyManager, nullptr, false, missileIdCounter, 0.0, 0.0);

    auto missileData = std::make_shared<MissileData>(missile, simulationTime.load(), false);

    hashTableLauncher.addMissile(missileIdCounter++, missileData);
}

void Launcher::updateMissileMovements(HashTableOfObject &hashTableLauncher)
{
    for (const auto &pair : hashTableLauncher.getAllMissiles())
    {
        advanceMissile( pair.second, typeObject ::original);
    }
}