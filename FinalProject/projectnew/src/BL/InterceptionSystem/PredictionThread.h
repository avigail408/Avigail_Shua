#pragma once

#include <atomic>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <thread>
#include "../Radar/RadarObjects.h"
#include "../Radar/HashRadarObjects.h"
#include "HashThreadManager.h"
#include "../Utils/MissileUtils.h"

#include <mutex>
#include <condition_variable>
#include <chrono>

void predictionThread(HashRadarObjects &hashRadarObjects, HashThreadManager &hashthreadManager, std::atomic<bool> &running);
