#ifndef SIMULATION_H
#define SIMULATION_H
#include <sstream>
#include "../BL/MissileLauncher/Missile.h"
#include "../BL/MissileLauncher/MissileData.h"
#include "../BL/MissileLauncher/HashTableOfObject.h"

void initializeSimulationLogger();
void closeSimulationLogger();
double getCurrentTimestamp();
void simulation(Eigen::Vector3d position, int id, typeObject objType);

#endif 