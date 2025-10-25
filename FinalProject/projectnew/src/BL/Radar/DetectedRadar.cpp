#include "DetectedRadar.h"
#include <iostream>
#include <random>
#include <Eigen/Dense>
#include <thread>
#include <chrono>
#include "../../DAL/Globals.h"
#include "../../GUI/Simulation.h"
#include "../Utils/MissileUtils.h"

void checkRadarDetected(HashTableOfObject &hashTableLauncher, HashRadarObjects &hashRadarObjects, const std::vector<int> &idsToCheck)
{
    std::default_random_engine generator(std::random_device{}());
    std::normal_distribution<double> rangeNoise(0.0, 5.0);
    std::normal_distribution<double> angleNoise(0.0, 0.2);

    for (int id : idsToCheck)
    {
        auto missileData = hashTableLauncher.getMissileById(id);
        if (!missileData)
            continue;
        auto missileLock = missileData->getSharedLock();
        if (missileData->getStatus() != MissileStatus::Active)
            continue;

        Eigen::Vector3d missilePos = missileData->getMissile()->getPosition();
        Eigen::Vector3d geoMissilePos = cartesianToGeo(missilePos);

    
        // מיקום הטיל במערכת קרטזית
        Eigen::Vector3d objectPosition = missileData->getMissile()->getPosition();

        // חישוב טווח, אזימוט, אלבציה ביחס לרדאר
        double azimuthDeg, elevationDeg, range;
        cartesianToAzElRange(objectPosition, radarCartesian, azimuthDeg, elevationDeg, range);
        double radialVelocity = missileData->getMissile()->calculateRadialVelocity(
            missileData->getRelativeVelocity(), objectPosition);

        //  if (radar.isObjectDetected(range, azimuthDeg, elevationDeg))
        if(true)
        {
            range += rangeNoise(generator);
            azimuthDeg += angleNoise(generator);
            elevationDeg += angleNoise(generator);
            radialVelocity += rangeNoise(generator);

            // המרה חזרה לקרטזית והדפסה
            Eigen::Vector3d cartesian = convertFromAzimuthElevation(azimuthDeg, elevationDeg, range,nullptr, nullptr);
            Eigen::Vector3d geocartesian = cartesianToGeo(cartesian);

            std::cout << "Converted back to cartesian: x=" << geocartesian.x()
                      << " y=" << geocartesian.y()
                      << " z=" << geocartesian.z() << std::endl;

            std::cout << "delta x=" << cartesian.x() - missilePos.x()
                      << " delta y=" << cartesian.y() - missilePos.y()
                      << " delta z=" << cartesian.z() - missilePos.z() << std::endl;

            RadarObjects radarObject(range, azimuthDeg, elevationDeg,
                                     missileData->getMissile()->getRadarSignature(),
                                     getCurrentTimestamp(), radialVelocity);

            hashRadarObjects.addRadarObjects(id, radarObject);
            std::cout << "Radar received: id=" << id 
          << ", timestamp=" << radarObject.getTimestamp() 
          << ", queueSize=" << hashRadarObjects.getQueueSize(id) 
          << std::endl;

        }
        std::this_thread::sleep_for(std::chrono::milliseconds(sleepTimeRadar));
    }
}
