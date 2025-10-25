#pragma once

#include <Eigen/Dense>
#include <cmath>
#include <atomic>
#include <mutex>
#include "../BL/InterceptionSystem/PopulationMap.h"
#include "../BL/InterceptionSystem/InterceptorMissileArray.h"
#include "../BL/Radar/Radar.h"
#include <proj.h>
#include "AttributeRangesManager.h"
#define M_PI 3.14159265358979323846

#define DEG_TO_RAD(angle) ((angle) * M_PI / 180.0)
#define RAD_TO_DEG(rad) (rad * 180.0 / M_PI)

constexpr double LAT_MIN = 32.0416;
constexpr double LAT_MAX = 32.1290;
constexpr double LON_MIN = 34.7283;
constexpr double LON_MAX = 34.8353;

constexpr double EARTHRADIUS = 6371000.0;
constexpr double GROUNDAIRDENSITY = 1.225;
extern PopulationMap popMap;

extern std::mutex simulationFileMutex;
extern std::mutex simulationMutex;

extern double detectionRange;
extern double horizonlRange;
extern double verticalAngle;

extern double sigma_range;
extern double sigma_azimuth;
extern double sigma_elevation;
extern double sigma_rv;

extern double sigma_pos;
extern double sigma_vel;
extern double sigma_acc;

extern int stateDim;
extern int measurementDim;
extern double minElevationToLaunch;

constexpr int NumOfSemaphoreRadar = 1;
constexpr int NumOfSemaphorePrediction = 1;
// constexpr int sleepTimeLaunch = 100;
// constexpr int sleepTimeRadar = 120;
// constexpr int sleepTimePrediction = 110;
// constexpr int loopRatePrediction = 90;
constexpr int sleepTimeLaunch = 100;
constexpr int sleepTimeRadar = 120;
constexpr int sleepTimePrediction = 120;
constexpr int loopRatePrediction = 120;
constexpr double a = 6378137.0;         
constexpr double e2 = 0.00669437999014; 
constexpr double G = 6.67430e-11;
constexpr double EARTH_MASS = 5.972e24; 
constexpr int Azimuth = 360;           
constexpr int Elevation = 90;          
constexpr int angleStep = 10;          

extern Eigen::Vector3d radarPosition;
extern Eigen::Vector3d radarDirection;
extern Eigen::Vector3d radarCartesian;
extern InterceptorMissileArray interceptorManager;
extern AttributeRangesManager enemyManager;
extern Radar radar;
extern int numThreadsOfinterceptor;
extern std::atomic<double> simulationTime; 
extern double timeStep;
extern int missileIdCounter;
extern double timeStep;

enum class typeObject
{
    original,
    kalman,
    interceptor,
    ground
};

extern std::atomic<int> TimeCheck;
constexpr double R_AIR = 287.05;    
constexpr double GRAVITY = 9.80665; 

constexpr double TROPOSPHERE_MAX = 11000.0;
constexpr double LOWER_STRATOSPHERE_MAX = 20000.0;
constexpr double MID_STRATOSPHERE_MAX = 47000.0;
constexpr double UPPER_STRATOSPHERE_MAX = 51000.0;
constexpr double MESOSPHERE_MAX = 85000.0;
constexpr double MESOPAUSE_MAX = 100000.0;