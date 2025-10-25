#include "RadarThread.h"
#include "DetectedRadar.h"
#include <thread>
#include <chrono>
#include <iostream>
#include <vector>
#include <mutex>
#include <semaphore>

void radarThread(HashRadarObjects &hashRadarObjects, HashTableOfObject &hashTableLauncher, std::atomic<bool> &running)
{
    static std::counting_semaphore<NumOfSemaphoreRadar> sem(NumOfSemaphoreRadar);
    while (running.load())
    {


        std::vector<int> currentIds;
        {
            auto lock = hashTableLauncher.getSharedLock();
            for (const auto &pair : hashTableLauncher.getAllMissiles())
                if (pair.second->getStatus() == MissileStatus::Active) 
                    currentIds.push_back(pair.first);
        }

        if (!currentIds.empty())
        {
            sem.acquire(); 

            std::thread([currentIds, &hashRadarObjects, &hashTableLauncher]()
                        {
                            checkRadarDetected(hashTableLauncher, hashRadarObjects, currentIds);
                            sem.release(); 
                        })
                .detach();
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(sleepTimeRadar));
    }
}