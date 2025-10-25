#include <cstdlib> //הגרלות
#include <ctime>   //הגרלות איתחול
#include <random>
#include <memory>
#include <thread>
#include <atomic>
#include <Eigen/Dense>
#include <iostream>
#include "BL/Utils/MissileUtils.h"

#include "BL/MissileLauncher/Launcher.h"
#include "BL/Radar/Radar.h"
#include "BL/Radar/RadarThread.h"
#include "BL/InterceptionSystem/PredictionThread.h"
#include "DAL/Globals.h"
#include "GUI/Simulation.h"
#include "BL/MissileLauncher/MissileData.h"
#include "BL/InterceptionSystem/InterceptorMissile.h"
#include "DAL/MissileFileLoader.h"
#include "DAL/AttributeRangesManager.h"

#include "BL/InterceptionSystem/InterceptorMissileArray.h"
#include "BL/InterceptionSystem/MissileTracker.h"
#include "BL/InterceptionSystem/PopulationMap.h"

void radarThread(HashRadarObjects &hashRadarObjects, HashTableOfObject &hashTableLauncher, std::atomic<bool> &running);
void predictionThread(HashRadarObjects &hashRadarObjects, HashThreadManager &hashthreadManager, std::atomic<bool> &running);

int main()
{
    if (!popMap.loadFromFile("area_population.json"))
    {
        std::cerr << "Failed to load population data!" << std::endl;
        return 1;
    }

    
    radarCartesian = geoToCartesian(radarPosition.x(), radarPosition.y(), radarPosition.z());

    HashRadarObjects hashRadarObjects;
    HashTableOfObject hashTableLauncher;
    HashThreadManager hashThreadManager;

    loadMissiles(MissileLoadTarget::InterceptorAVL, &interceptorManager, nullptr);

    loadMissiles(MissileLoadTarget::EnemyArray, nullptr, &enemyManager);
    std::cout << "\n--- Printing all missiles in order (lowest values first) ---\n";
    interceptorManager.printAll();
    std::atomic<bool> running(true);

    Launcher launcher;

     std::thread radarThreadInstance(radarThread, std::ref(hashRadarObjects), std::ref(hashTableLauncher), std::ref(running));
     std::thread predictionThreadInstance(predictionThread, std::ref(hashRadarObjects), std::ref(hashThreadManager), std::ref(running));
     bool missileLaunched = false;

    while (true)
    {
        simulationTime.fetch_add(timeStep);
        if (missileLaunched == false)
        {
            missileLaunched = true;
            launcher.launchMissile(hashTableLauncher, missileIdCounter);
        }

        // if (std::rand() % 100 < 30)
        //     launcher.launchMissile(hashTableLauncher, missileIdCounter);

        launcher.updateMissileMovements(hashTableLauncher);
        std::this_thread::sleep_for(std::chrono::milliseconds(sleepTimeLaunch));
    }

    running = false;
     radarThreadInstance.join();
     predictionThreadInstance.join();

    closeSimulationLogger();
    return 0;
}
