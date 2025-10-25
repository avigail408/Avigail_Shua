#ifndef INTERCEPTOR_MISSILE_H
#define INTERCEPTOR_MISSILE_H

#include "../MissileLauncher/Missile.h"
#include <Eigen/Dense>

class InterceptorMissile : public Missile
{
private:
    double impactRadius;
    bool exploded;
    Eigen::Vector3d targetPosition;
    double maxAltitude;
    double maxRange;    
    double reactionTime; 

public:
    InterceptorMissile(int id, const Eigen::Vector3d &position, const Eigen::Vector3d &velocity, double mass, double fuelMass,
                       double fuelBurnRate, double exhaustVelocity, double crossSectionArea, double wingArea,
                       double angleOfAttack, double dragCoefficient, double liftCoefficient, double radarSignature,
                       double impactRadius, double maxAltitude, double maxRange, double reactionTime);

    void updateTargetPosition(const Eigen::Vector3d &newTargetPosition);
    bool checkForImpact() const;
    void explode();
    bool hasExploded() const;
    double getMaxAltitude() const;
    double getMaxRange() const;
    double getReactionTime() const;
    double getImpactRadius() const ;

};

#endif 
