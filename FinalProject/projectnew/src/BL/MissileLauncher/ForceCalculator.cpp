#include "ForceCalculator.h"
#include <Eigen/Dense>
#include <iostream>
#include <cmath>

Eigen::Vector3d ForceCalculator::calculateDragForce(const Eigen::Vector3d &relativeVelocity, double crossSectionArea, double dragCoefficient, double airDensity)
{
    double speed = relativeVelocity.norm();
    double dragMagnitude = 0.5 * dragCoefficient * airDensity * speed * speed * crossSectionArea;
    Eigen::Vector3d dragDirection = -relativeVelocity.normalized();
    return dragDirection * dragMagnitude;
}

Eigen::Vector3d ForceCalculator::calculateLiftForce(const Eigen::Vector3d &relativeVelocity, double wingArea, double liftCoefficient, double airDensity, const Eigen::Vector3d &liftDirection)
{
    double speed = relativeVelocity.norm();
    double liftMagnitude = 0.5 * liftCoefficient * airDensity * speed * speed * wingArea;


    return liftDirection * liftMagnitude;
}

Eigen::Vector3d ForceCalculator::calculateGravityForce(const Eigen::Vector3d &direction, double mass, double distanceFromCenter)
{
    double g = G * EARTH_MASS / (distanceFromCenter * distanceFromCenter);
    return direction * mass * g;
}
Eigen::Vector3d ForceCalculator::calculateThrustForce(double fuelBurnRate, double exhaustVelocity, const Eigen::Vector3d &direction)
{
    double thrustMagnitude = fuelBurnRate * exhaustVelocity;
    return direction.normalized() * thrustMagnitude;
}

Eigen::Vector3d ForceCalculator::calculateAcceleration(const Eigen::Vector3d &netForce, double mass)
{
    return netForce / mass;
}
