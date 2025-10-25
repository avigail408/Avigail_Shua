#ifndef MISSILEUTILS_H
#define MISSILEUTILS_H
#include <optional>
//#include <Eigen/Dense>
#include <memory>
#include <vector>
#include <iostream>
#include <cstdlib>

#include "../MissileLauncher/Missile.h"
#include "../MissileLauncher/MissileData.h"
#include "../InterceptionSystem/InterceptorMissile.h"
#include "../InterceptionSystem/InterceptorMissileArray.h"
#include "../MissileLauncher/ForceCalculator.h"
#include "../../DAL/AttributeRangesManager.h"
#include "../../DAL/Globals.h"


struct LocalFrame
{
    Eigen::Vector3d forward;
    Eigen::Vector3d right;
    Eigen::Vector3d up;
    Eigen::Vector3d north;
    Eigen::Vector3d east;
};

LocalFrame getLocalFrame(const Eigen::Vector3d &direction = Eigen::Vector3d::Zero());
// Eigen::Vector3d convertFromAzimuthElevations(double azimuthDeg,
//                                             double elevationDeg, double distance);

double randomDouble(double a, double b);
void cartesianToAzElRange(const Eigen::Vector3d& pos, const Eigen::Vector3d& radarCartesian,
                          double& azimuthDeg, double& elevationDeg, double& range);

// Eigen::Vector3d convertFromAzimuthElevation(double azimuthDeg,
//                                             double elevationDeg,
//                                             double distance,
//                                             const Eigen::Vector3d *originPtr,
//                                             const Eigen::Vector3d *directionPtr);
Eigen::Vector3d convertFromAzimuthElevation(double azimuthDeg,
                                            double elevationDeg,
                                            double distance,
                                            const Eigen::Vector3d* originPtr = nullptr,
                                            const Eigen::Vector3d* directionPtr = nullptr);

// Eigen::Vector3d calculateBallisticVelocity(
//     const Eigen::Vector3d &launchPosition,
//     const Eigen::Vector3d &impactPoint,
//     double initialSpeed);

Eigen::Vector3d cartesianToGeo(const Eigen::Vector3d &pos);
Eigen::Vector3d geoToCartesian(double latitude,
                               double longitude,
                               double heightAboveGround);

std::shared_ptr<Missile> createMissile(AttributeRangesManager *enemyRangesManager,
                                       InterceptorMissileArray *interceptorArray,
                                       bool isInterceptor,
                                       int idMissile,
                                       double launchAzimuth,
                                       double launchElevation);

void advanceMissile(std::shared_ptr<MissileData> missileData,
                    typeObject type);

Eigen::Vector3d computeLaunchDirection(double azimuthDeg, double elevationDeg,
                                       const Eigen::Vector3d &up,
                                       const Eigen::Vector3d &north,
                                       const Eigen::Vector3d &east);
Eigen::Vector3d azElToDirection(double azimuthDeg, double elevationDeg, 
                                const Eigen::Vector3d &north,
                                const Eigen::Vector3d &east,
                                const Eigen::Vector3d &up);

#endif // MISSILEUTILS_H
