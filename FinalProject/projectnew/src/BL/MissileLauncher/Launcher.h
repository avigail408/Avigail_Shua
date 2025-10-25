#ifndef LAUNCHER_H
#define LAUNCHER_H

#include "HashTableOfObject.h"
#include "../../DAL/AttributeRangesManager.h"
#include <memory>
#include <Eigen/Dense>
#include "../../DAL/Globals.h"

class Launcher
{
public:
    void launchMissile(HashTableOfObject &hashTableLauncher, int &missileIdCounter);
    void updateMissileMovements(HashTableOfObject &hashTableLauncher);
};

#endif // LAUNCHER_H
