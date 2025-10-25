#include "Missile.h"
#include <iomanip> // נדרש עבור std::setprecision
#include "../../DAL/Globals.h"


Missile::Missile(int id, const Eigen::Vector3d &position, const Eigen::Vector3d &velocity, double mass, double fuelMass,
                 double fuelBurnRate, double exhaustVelocity, double crossSectionArea,
                 double wingArea, double angleOfAttack, double dragCoefficient, double liftCoefficient, double radarSignature)
    : id(id),
      position(position),
      velocity(velocity),
      mass(mass),
      fuelMass(fuelMass),
      fuelBurnRate(fuelBurnRate),
      exhaustVelocity(exhaustVelocity),
      crossSectionArea(crossSectionArea),
      wingArea(wingArea),
      angleOfAttack(angleOfAttack),
      dragCoefficient(dragCoefficient),
      liftCoefficient(liftCoefficient),
      radarSignature(radarSignature)
{
}



double Missile::calculateRadialVelocity(const Eigen::Vector3d &velocity, const Eigen::Vector3d &missilePosition) const
{
    Eigen::Vector3d relativePosition = radarCartesian - missilePosition;
    Eigen::Vector3d relativeVelocity = velocity; 
    double radialVelocity = relativeVelocity.dot(relativePosition.normalized());
    return radialVelocity;
}
Eigen::Vector3d Missile::getPosition() const { return position; }
Eigen::Vector3d Missile::getVelocity() const { return velocity; }
double Missile::getMass() const { return mass; }
double Missile::getFuelMass() const { return fuelMass; }
double Missile::getFuelBurnRate() const { return fuelBurnRate; }
double Missile::getExhaustVelocity() const { return exhaustVelocity; }
double Missile::getCrossSectionArea() const { return crossSectionArea; }
double Missile::getWingArea() const { return wingArea; }
double Missile::getAngleOfAttack() const { return angleOfAttack; }
double Missile::getDragCoefficient() const { return dragCoefficient; }
double Missile::getLiftCoefficient() const { return liftCoefficient; }
int Missile::getID() const { return id; }
double Missile::getRadarSignature() const { return radarSignature; }

void Missile::setVelocity(const Eigen::Vector3d &velocity) { this->velocity = velocity; }
void Missile::setPosition(const Eigen::Vector3d &position) { this->position = position; }

void Missile::setFuelMass(double newFuelMass)
{
    if (newFuelMass < 0)
        newFuelMass = 0; 
    fuelMass = newFuelMass;
}

void Missile::updateMass(double timeStep)
{
    if (fuelMass == -1)
    {
        return;
    }

    if (fuelMass > 0)
    {
        double fuelConsumed = fuelBurnRate * timeStep;
        fuelMass -= fuelConsumed;

        if (fuelMass < 0)
            fuelMass = 0; 
        mass -= fuelConsumed;

        if (mass < 0)
            mass = 0; 
    }
}

void Missile::setLiftCoefficient(double liftCoefficient)
{
    this->liftCoefficient = liftCoefficient;
}

void Missile::setDragCoefficient(double dragCoefficient)
{
    this->dragCoefficient = dragCoefficient;
}
