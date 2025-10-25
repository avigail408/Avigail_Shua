#pragma once
#include <unordered_map>
#include <queue>
#include <shared_mutex>
#include "RadarObjects.h"
#include <mutex>

class HashRadarObjects
{
private:
    struct QueueWithMutex
    {
        std::queue<RadarObjects> queue;
        mutable std::shared_mutex mutex; 
    };

    std::unordered_map<int, QueueWithMutex> hashTableRadar;
    mutable std::shared_mutex tableMutex; 

public:
    void addRadarObjects(int id, const RadarObjects &data);
    std::queue<RadarObjects>& getRadarObjects(int id);
    size_t getQueueSize(int id);
    void popUpToNObjects(int id, size_t n, std::queue<RadarObjects>& destQueue);
    std::unordered_map<int, QueueWithMutex> &getAllMissiles();

    std::shared_lock<std::shared_mutex> getSharedLock() const;
    std::unique_lock<std::shared_mutex> getExclusiveLock();
};