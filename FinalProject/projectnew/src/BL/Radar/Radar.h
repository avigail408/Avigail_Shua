#pragma once
#include <Eigen/Dense>

class Radar {
private:
    Eigen::Vector3d position;
    Eigen::Vector3d direction;
    double detectionRange;
    double horizontalAngle;
    double verticalAngle;

public:
    Radar(const Eigen::Vector3d &position, const Eigen::Vector3d &direction, double detectionRange, double horizontalAngle, double verticalAngle);

    bool isObjectDetected(double range, double horizontalAngleToObject, double verticalAngleToObject) const;

    // 
    Eigen::Vector3d getPosition() const;
    Eigen::Vector3d getDirection() const;
    double getDetectionRange() const;
    double getHorizontalAngle() const;
    double getVerticalAngle() const;
};