#include "Radar.h"
#include <Eigen/Dense>
#include <cmath>

Radar::Radar(const Eigen::Vector3d &position, const Eigen::Vector3d &direction, double detectionRange, double horizontalAngle, double verticalAngle)
    : position(position),
      direction(direction.normalized()),
      detectionRange(detectionRange),
      horizontalAngle(horizontalAngle),
      verticalAngle(verticalAngle)
{
}

bool Radar::isObjectDetected(double range, double horizontalAngleToObject, double verticalAngleToObject) const
{
    if (range > detectionRange)
        return false;
    if (std::abs(horizontalAngleToObject) > (horizontalAngle / 2.0))
        return false;
    if (std::abs(verticalAngleToObject) > (verticalAngle / 2.0))
        return false;
    return true;
}

Eigen::Vector3d Radar::getPosition() const { return position; }
Eigen::Vector3d Radar::getDirection() const { return direction; }
double Radar::getDetectionRange() const { return detectionRange; }
double Radar::getHorizontalAngle() const { return horizontalAngle; }
double Radar::getVerticalAngle() const { return verticalAngle; }