#include "InterceptorMissile.h"
#include <iostream>
#include <cmath>

InterceptorMissile::InterceptorMissile(int id, const Eigen::Vector3d& position, const Eigen::Vector3d& velocity, double mass,
                                       double fuelMass, double fuelBurnRate, double exhaustVelocity,
                                       double crossSectionArea, double wingArea, double angleOfAttack,
                                       double dragCoefficient, double liftCoefficient, double radarSignature,
                                       double impactRadius, double maxAltitude, double maxRange, double reactionTime)
    : Missile(id, position, velocity, mass, fuelMass, fuelBurnRate, exhaustVelocity, crossSectionArea, wingArea,
              angleOfAttack, dragCoefficient, liftCoefficient, radarSignature),
      impactRadius(impactRadius),
      exploded(false),
      maxAltitude(maxAltitude),
      maxRange(maxRange),
      reactionTime(reactionTime) {}

void InterceptorMissile::updateTargetPosition(const Eigen::Vector3d& newTargetPosition) {
    if (hasExploded()) return;
    targetPosition = newTargetPosition;
}

bool InterceptorMissile::checkForImpact() const {
    double distance = (getPosition() - targetPosition).norm();
    return distance <= impactRadius;
}

void InterceptorMissile::explode() {
    if (!exploded) {
        exploded = true;
        Eigen::Vector3d pos = getPosition();
        std::cout << "Interceptor missile exploded at position: " << pos.x() << ", "
                  << pos.y() << ", " << pos.z() << std::endl;
    }
}

bool InterceptorMissile::hasExploded() const {
    return exploded;
}

double InterceptorMissile::getMaxAltitude() const {
    return maxAltitude;
}

double InterceptorMissile::getMaxRange() const {
    return maxRange;
}

double InterceptorMissile::getReactionTime() const {
    return reactionTime;
}

double InterceptorMissile::getImpactRadius() const {
    return impactRadius;
}
