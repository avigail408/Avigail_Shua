#ifndef MISSILE_H
#define MISSILE_H

#include <Eigen/Dense>
#include <iostream>
#include <cmath>

class Missile
{
private:
    int id;                        
    Eigen::Vector3d position;      
    Eigen::Vector3d velocity;      
    double mass;                   
    double fuelMass;               
    double fuelBurnRate;           
    double exhaustVelocity;        
    double crossSectionArea;       
    double wingArea;               
    double angleOfAttack;          
    double dragCoefficient;        
    double liftCoefficient;        
    double radarSignature;         

public:
    Missile(int id, const Eigen::Vector3d &position, const Eigen::Vector3d &velocity, double mass, double fuelMass,
            double fuelBurnRate, double exhaustVelocity, double crossSectionArea,
            double wingArea, double angleOfAttack, double dragCoefficient, double liftCoefficient, double radarSignature);

    Eigen::Vector3d getPosition() const;
    Eigen::Vector3d getVelocity() const;
    double getMass() const;
    double getFuelMass() const;
    double getFuelBurnRate() const;
    double getExhaustVelocity() const;
    double getCrossSectionArea() const;
    double getWingArea() const;
    double getAngleOfAttack() const;
    double getDragCoefficient() const;
    double getLiftCoefficient() const;
    int getID() const;
    double getRadarSignature() const;

    void setVelocity(const Eigen::Vector3d &velocity);
    void setPosition(const Eigen::Vector3d &position);
    void setFuelMass(double newFuelMass);
    void setAngleOfAttack(double angle);
    void setLiftCoefficient(double liftCoefficient);
    void setDragCoefficient(double dragCoefficient);

    void updateMass(double timeStep);

    double calculateRadialVelocity(const Eigen::Vector3d &velocity, const Eigen::Vector3d &missilePosition) const;
};

#endif 
