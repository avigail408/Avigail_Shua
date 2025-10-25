#pragma once
#include <thread>
#include <unordered_map>
#include <mutex>
#include <queue> 
#include <atomic>
#include "../Radar/HashRadarObjects.h"

struct ThreadData
{
    std::thread thread;
    std::queue<RadarObjects> positionQueue; 
};

class HashThreadManager
{
private:
    std::unordered_map<int, ThreadData> threads;
    std::mutex managerMutex;

public:
    HashThreadManager();

    bool isThreadActive(int id);
    void addThread(int id, HashRadarObjects &hashRadarObjects);

    std::queue<RadarObjects> &getPositionQueue(int id);
    std::mutex& getManagerMutex();
};