#pragma once
#include "HashRadarObjects.h"
#include "../MissileLauncher/HashTableOfObject.h"
#include "Radar.h"
#include <atomic>
#include "../../DAL/Globals.h"

void radarThread(HashRadarObjects &hashRadarObjects, HashTableOfObject &hashTableLauncher, std::atomic<bool> &running);