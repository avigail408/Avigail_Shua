#include "HashRadarObjects.h"
#include <iostream>

void HashRadarObjects::addRadarObjects(int id, const RadarObjects &data)
{
    {
        std::unique_lock<std::shared_mutex> tableLock(tableMutex);
        hashTableRadar.try_emplace(id);
    } 

    std::unique_lock<std::shared_mutex> queueLock(hashTableRadar[id].mutex);
    hashTableRadar[id].queue.push(data);
}

void HashRadarObjects::popUpToNObjects(int id, size_t n, std::queue<RadarObjects>& destQueue)
{

    std::unique_lock<std::shared_mutex> queueLock(hashTableRadar[id].mutex);
    auto &queue = hashTableRadar[id].queue;
    while (!queue.empty() && n > 0)
    {
        destQueue.push(queue.front());
        queue.pop();
        --n;
    }
}

std::queue<RadarObjects>& HashRadarObjects::getRadarObjects(int id)
{
    std::shared_lock<std::shared_mutex> tableLock(tableMutex); 
    return hashTableRadar[id].queue;
}

size_t HashRadarObjects::getQueueSize(int id)
{
    std::shared_lock<std::shared_mutex> tableLock(tableMutex); 
    std::shared_lock<std::shared_mutex> queueLock(hashTableRadar[id].mutex); 
    return hashTableRadar[id].queue.size();
}



std::unordered_map<int, HashRadarObjects::QueueWithMutex> &HashRadarObjects::getAllMissiles()
{
    return hashTableRadar;
}

std::shared_lock<std::shared_mutex> HashRadarObjects::getSharedLock() const
{
    return std::shared_lock<std::shared_mutex>(tableMutex);
}

std::unique_lock<std::shared_mutex> HashRadarObjects::getExclusiveLock()
{
    return std::unique_lock<std::shared_mutex>(tableMutex);
}
