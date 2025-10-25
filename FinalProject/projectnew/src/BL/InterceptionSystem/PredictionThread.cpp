
#include "PredictionThread.h"
#include <semaphore>
#include <thread>
#include <vector>
#include <chrono>
#include "../../DAL/Globals.h"

void predictionThread(HashRadarObjects &hashRadarObjects, HashThreadManager &hashthreadManager, std::atomic<bool> &running)
{
    static std::counting_semaphore<NumOfSemaphorePrediction> sem(NumOfSemaphorePrediction);
    while (running.load())
    {
        std::vector<int> ids;
        {
            auto lock = hashRadarObjects.getSharedLock();
            for (const auto &entry : hashRadarObjects.getAllMissiles())
                ids.push_back(entry.first);
        }
       
        for (int id : ids)
        {
            if (hashRadarObjects.getQueueSize(id) >= 3 && !hashthreadManager.isThreadActive(id))
            {

                sem.acquire();
                std::thread([id, &hashRadarObjects, &hashthreadManager]()
                            {
                                hashthreadManager.addThread(id, hashRadarObjects);
                                sem.release(); })
                    .detach();
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(loopRatePrediction));
    }
}