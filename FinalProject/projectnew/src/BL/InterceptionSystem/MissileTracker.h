#pragma once

#include "HashThreadManager.h"
#include "../Radar/HashRadarObjects.h"
#include "../MissileLauncher/MissileData.h"
#include "InterceptorMissile.h"
#include <Eigen/Dense>
#include <memory>
#include "PopulationMap.h"

void Interceptor(const Eigen::VectorXd &enemy_state);


double calculateMaxAltitude(const Eigen::VectorXd &state);
 Eigen::Vector3d calculateGroundImpact(const Eigen::VectorXd &state, int id);
void missileTracker(int id, HashRadarObjects &hashRadarObjects, HashThreadManager &hashThreadManager);
