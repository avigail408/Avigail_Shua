#ifndef FORCE_CALCULATOR_H
#define FORCE_CALCULATOR_H
#include "WeatherApi.h"
#include <Eigen/Dense>
#include <cmath>
#include <stdexcept>
#include <iostream>
#include "../../DAL/Globals.h"



class ForceCalculator
{
public:
    static Eigen::Vector3d calculateDragForce(const Eigen::Vector3d& relativeVelocity, double crossSectionArea, double dragCoefficient, double airDensity);
    static Eigen::Vector3d calculateLiftForce(const Eigen::Vector3d& relativeVelocity, double wingArea, double liftCoefficient, double airDensity, const Eigen::Vector3d& liftDirection);
    static Eigen::Vector3d calculateGravityForce(const Eigen::Vector3d &direction, double mass, double distanceFromCenter);

    static Eigen::Vector3d calculateThrustForce(double fuelBurnRate, double exhaustVelocity, const Eigen::Vector3d& direction);
    static Eigen::Vector3d calculateAcceleration(const Eigen::Vector3d& netForce, double mass);
};

#endif 
