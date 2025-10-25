#ifndef RADAR_OBJECT_H
#define RADAR_OBJECT_H

class RadarObjects
{
private:
    double range;
    double azimuthDeg;
    double elevationDeg;
    double radasignature;
    double timestamp;
    double redialVelocity; 
public:
    RadarObjects(double range, double azimuthDeg, double elevationDeg, double radasignature, double timestamp, double redialVelocity);

    RadarObjects(); 

    double getRange() const;
    double getAzimuthDeg() const;
    double getElevationDeg() const;
    double getRadasignature() const;
    double getTimestamp() const;
    double getRedialVelocity() const; 

    void setRange(double newRange);
    void setAzimuthDeg(double newAzimuthDeg);
    void setElevationDeg(double newElevationDeg);
    void setRadasignature(double newRadasignature);
    void setTimestamp(double newTimestamp);
    void setRedialVelocity(double newRedialVelocity); 
};

#endif 