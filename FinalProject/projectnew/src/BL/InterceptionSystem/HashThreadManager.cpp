#include "HashThreadManager.h"

#include <iostream>
#include <stdexcept>

#include "MissileTracker.h"

HashThreadManager::HashThreadManager() {}

bool HashThreadManager::isThreadActive(int id)
{
    std::lock_guard<std::mutex> lock(managerMutex);
    return threads.find(id) != threads.end();
}

void HashThreadManager::addThread(int id, HashRadarObjects &hashRadarObjects)
{
    std::unique_lock<std::mutex> lock(managerMutex);

    ThreadData &threadData = threads[id];

    threadData.thread = std::thread([this, id, &hashRadarObjects]()
                                    { missileTracker(id, hashRadarObjects, *this); });
}

std::queue<RadarObjects> &HashThreadManager::getPositionQueue(int id)
{
    return threads[id].positionQueue;
}
std::mutex &HashThreadManager::getManagerMutex()
{
    return managerMutex;
}
