#ifndef MISSILEDATA_H
#define MISSILEDATA_H

#include "ForceCalculator.h"
#include "../../DAL/Globals.h"
#include "Missile.h"
#include "WeatherApi.h"
#include <mutex>
#include <memory>
#include <ctime>
#include <iostream>
#include <cmath>
#include <shared_mutex>
#include <Eigen/Dense>


enum MissileStatus
{
    Active,
    Missed,
    OnGround,
    Intercepted
};

enum WeatherCalculationType
{
    AirDensity,
    WindVelocity
};

class MissileData
{
private:
    mutable std::shared_mutex mutex;
    std::shared_ptr<Missile> missile;
    double launchTime;
    Eigen::Vector3d geoPosition;
    double groundHeight;
    double heightAboveGround;
    Eigen::Vector3d relativeVelocity;
    Eigen::Vector3d windVelocity;
    Eigen::Vector3d thrustDirection;
    Eigen::Vector3d netForce;
    Eigen::Vector3d previousAcceleration;
    MissileStatus status;
    bool isInterceptor = false; 

    double lastWeatherUpdateTime = -1;
    double cachedAirDensity = GROUNDAIRDENSITY;
    Eigen::Vector3d cachedWindVelocity = Eigen::Vector3d::Zero();

public:
    MissileData(std::shared_ptr<Missile> missile, double time, bool isInterceptor);

    void updateGeoPosition();
    void updateWeather(); 
    void updateWindVelocity();
    void updateRelativeVelocity();
    void updateMissileCoefficient();
    void updatePreviousAcceleration();
    void updateNetForce();
    void updateMissileState(); 
    void updateDthrustDirection();

    void updateGroundHeight(double groundHeight);

    MissileStatus getStatus() const;
    void setStatus(MissileStatus newStatus);

    std::shared_ptr<Missile> getMissile() const;

    double getLaunchTime() const;
    Eigen::Vector3d getGeoPosition() const;
    Eigen::Vector3d getRelativeVelocity() const;
    Eigen::Vector3d getWindVelocity() const;
    Eigen::Vector3d getThrustDirection() const;
    Eigen::Vector3d getNetForce() const;
    Eigen::Vector3d getPreviousAcceleration() const;
    void setThrustDirection(const Eigen::Vector3d& newThrustDirection);
    bool getIsInterceptor() const { return isInterceptor; }
    void setIsInterceptor(bool val) { isInterceptor = val; }

    std::shared_lock<std::shared_mutex> getSharedLock() const;
    std::unique_lock<std::shared_mutex> getExclusiveLock();
};

#endif 