#include "MissileData.h"
#include "../Utils/MissileUtils.h"
#include <Eigen/Dense>
#include <iostream>
#include <cmath>

MissileData::MissileData(std::shared_ptr<Missile> missile, double time, bool isInterceptor)
    : missile(missile),
      launchTime(time),
      geoPosition(cartesianToGeo(missile->getPosition())), // ← שינוי כאן
      relativeVelocity(Eigen::Vector3d::Zero()),
      windVelocity(Eigen::Vector3d::Zero()),
      thrustDirection(Eigen::Vector3d::Zero()),
      netForce(Eigen::Vector3d::Zero()),
      previousAcceleration(Eigen::Vector3d::Zero()),
      status(MissileStatus::Active),
      isInterceptor(isInterceptor),
      lastWeatherUpdateTime(-1),
      cachedAirDensity(GROUNDAIRDENSITY),
      cachedWindVelocity(Eigen::Vector3d::Zero())
{
}

void MissileData::updateGeoPosition()
{
    Eigen::Vector3d pos = missile->getPosition();
    geoPosition = cartesianToGeo(pos);
}

void MissileData::updateWeather()
{
    if (simulationTime - lastWeatherUpdateTime >= 1.0 || lastWeatherUpdateTime < 0)
    {
        WeatherAPI weather("7cc609520d52cb1eea0909facb29c8d6");
        if (weather.fetchWeatherData(geoPosition.x(), geoPosition.y()))
        {
            cachedAirDensity = weather.calculateAirDensityAtAltitude(geoPosition.z());
            double windSpeed = weather.getWindSpeed();
            double windDirectionRad = DEG_TO_RAD(weather.getWindDirection());
            cachedWindVelocity = Eigen::Vector3d(
                windSpeed * std::cos(windDirectionRad),
                windSpeed * std::sin(windDirectionRad),
                0);
        }
        else
        {
            cachedAirDensity = GROUNDAIRDENSITY;
            cachedWindVelocity = Eigen::Vector3d::Zero();
        }
        lastWeatherUpdateTime = simulationTime;
    }
}

void MissileData::updateWindVelocity()
{
    windVelocity = cachedWindVelocity;
}

void MissileData::updateRelativeVelocity()
{
    if (windVelocity.norm() == 0)
        relativeVelocity = missile->getVelocity();
    else
        relativeVelocity = missile->getVelocity() - windVelocity;
}

void MissileData::updateMissileCoefficient()
{
    Eigen::Vector3d airflowDirection = windVelocity.norm() > 0 ? windVelocity.normalized() : Eigen::Vector3d(1, 0, 0);
    Eigen::Vector3d normalizedVelocity = relativeVelocity.norm() > 0 ? relativeVelocity.normalized() : Eigen::Vector3d(1, 0, 0);
    Eigen::Vector3d normalizedAirflow = airflowDirection;
    double dotProduct = normalizedVelocity.dot(normalizedAirflow);
    double angleOfAttack = std::acos(std::clamp(dotProduct, -1.0, 1.0)) * 180.0 / M_PI;

    double liftCoefficient = missile->getLiftCoefficient();
    double dragCoefficient = missile->getDragCoefficient();

    if (angleOfAttack < 10.0)
    {
        liftCoefficient = 0.1 * angleOfAttack;
        dragCoefficient = 0.01 * angleOfAttack;
    }
    else
    {
        liftCoefficient = 1.0;
        dragCoefficient = 0.5;
    }

    missile->setLiftCoefficient(liftCoefficient);
    missile->setDragCoefficient(dragCoefficient);
}

void MissileData::updateDthrustDirection()
{
    Eigen::Vector3d v = missile->getVelocity();
    thrustDirection = v.norm() > 0 ? v.normalized() : missile->getPosition().normalized();
}

void MissileData::updateNetForce()
{
    double airDensity = cachedAirDensity;
    Eigen::Vector3d dragForce = ForceCalculator::calculateDragForce(relativeVelocity, missile->getCrossSectionArea(), missile->getDragCoefficient(), airDensity);
    Eigen::Vector3d up = missile->getPosition().normalized(); // 'position' = מיקום קרטזי של הטיל
    Eigen::Vector3d liftDirection = up.cross(relativeVelocity).cross(relativeVelocity).normalized();

    Eigen::Vector3d liftForce = ForceCalculator::calculateLiftForce(relativeVelocity, missile->getWingArea(), missile->getLiftCoefficient(), airDensity, liftDirection);
    Eigen::Vector3d currentMissilePosition = missile->getPosition();
    double r = currentMissilePosition.norm();
    Eigen::Vector3d gravityDirection = -currentMissilePosition.normalized();
    Eigen::Vector3d gravityForce = ForceCalculator::calculateGravityForce(gravityDirection, missile->getMass(), r);

    Eigen::Vector3d thrustForce = missile->getFuelMass() > 0 || missile->getFuelMass() == -1
                                      ? ForceCalculator::calculateThrustForce(missile->getFuelBurnRate(), missile->getExhaustVelocity(), thrustDirection)
                                      : Eigen::Vector3d(0, 0, 0);

  

    netForce = dragForce + liftForce + gravityForce + thrustForce;
}

void MissileData::updateMissileState()
{
    Eigen::Vector3d currentAcceleration = ForceCalculator::calculateAcceleration(netForce, missile->getMass());
    Eigen::Vector3d oldVelocity = missile->getVelocity();
    Eigen::Vector3d newVelocity = oldVelocity + currentAcceleration * timeStep;
    Eigen::Vector3d newPosition = missile->getPosition() + oldVelocity * timeStep + 0.5 * currentAcceleration * timeStep * timeStep;

    missile->setVelocity(newVelocity);
    missile->setPosition(newPosition);
    missile->updateMass(timeStep);

    previousAcceleration = currentAcceleration;

    if (geoPosition.z() <= 0.0)
    {
        status = MissileStatus::OnGround;
        std::cout << "Missile has hit the ground." << std::endl;
    }
}

MissileStatus MissileData::getStatus() const
{
    return status;
}

void MissileData::setStatus(MissileStatus newStatus)
{
    status = newStatus;
}

std::shared_ptr<Missile> MissileData::getMissile() const
{
    return missile;
}

double MissileData::getLaunchTime() const
{
    return launchTime;
}

Eigen::Vector3d MissileData::getGeoPosition() const
{
    return geoPosition;
}

Eigen::Vector3d MissileData::getRelativeVelocity() const
{
    return relativeVelocity;
}

Eigen::Vector3d MissileData::getWindVelocity() const
{
    return windVelocity;
}

Eigen::Vector3d MissileData::getThrustDirection() const
{
    return thrustDirection;
}

Eigen::Vector3d MissileData::getNetForce() const
{
    return netForce;
}

Eigen::Vector3d MissileData::getPreviousAcceleration() const
{
    return previousAcceleration;
}

std::shared_lock<std::shared_mutex> MissileData::getSharedLock() const
{
    return std::shared_lock<std::shared_mutex>(mutex);
}

std::unique_lock<std::shared_mutex> MissileData::getExclusiveLock()
{
    return std::unique_lock<std::shared_mutex>(mutex);
}

void MissileData::setThrustDirection(const Eigen::Vector3d &newThrustDirection)
{
    std::unique_lock<std::shared_mutex> lock(mutex);
    thrustDirection = newThrustDirection.normalized();
}
