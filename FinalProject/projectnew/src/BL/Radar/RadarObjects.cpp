#include "RadarObjects.h"

RadarObjects::RadarObjects(double range, double azimuthDeg, double elevationDeg, double radasignature, double timestamp, double redialVelocity)
    : range(range), azimuthDeg(azimuthDeg), elevationDeg(elevationDeg), radasignature(radasignature), timestamp(timestamp), redialVelocity(redialVelocity) {}

RadarObjects::RadarObjects()
    : range(0.0), azimuthDeg(0.0), elevationDeg(0.0), radasignature(0.0), timestamp(0.0),  redialVelocity(0.0) {} // ערכים ברירתיים

double RadarObjects::getRange() const { return range; }
double RadarObjects::getAzimuthDeg() const { return azimuthDeg; }
double RadarObjects::getElevationDeg() const { return elevationDeg; }
double RadarObjects::getRadasignature() const { return radasignature; }
double RadarObjects::getTimestamp() const { return timestamp; }
double RadarObjects::getRedialVelocity() const { return redialVelocity; } 

void RadarObjects::setRange(double newRange) { range = newRange; }
void RadarObjects::setAzimuthDeg(double newAzimuthDeg) { azimuthDeg = newAzimuthDeg; }
void RadarObjects::setElevationDeg(double newElevationDeg) { elevationDeg = newElevationDeg; }
void RadarObjects::setRadasignature(double newRadasignature) { radasignature = newRadasignature; }
void RadarObjects::setTimestamp(double newTimestamp) { timestamp = newTimestamp; }
void RadarObjects::setRedialVelocity(double newRedialVelocity) { redialVelocity = newRedialVelocity; }
