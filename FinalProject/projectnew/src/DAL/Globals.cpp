#include "Globals.h"

std::mutex simulationFileMutex;
std::mutex simulationMutex;

double detectionRange = 5000.0;
double horizonlRange = 180.0;
double verticalAngle = 90.0;

double sigma_range = 5.0;        
double sigma_azimuth = 0.0035;  
double sigma_elevation = 0.0035;
double sigma_rv = 5.0;          

double sigma_pos = 0.3;
double sigma_vel = 1.5;
double sigma_acc = 0.3;

        
double minElevationToLaunch = 10.0; 
PopulationMap popMap(LAT_MIN, LAT_MAX, LON_MIN, LON_MAX, 0.001);
int missileIdCounter = 0;

int numThreadsOfinterceptor = 9;
int stateDim = 9;
int measurementDim = 4;
Eigen::Vector3d radarPosition(34.7818, 32.0853, 10);
Eigen::Vector3d radarDirection = Eigen::Vector3d(1, 0, 0).normalized();
Eigen::Vector3d radarCartesian;

InterceptorMissileArray interceptorManager;
AttributeRangesManager enemyManager;
Radar radar(radarPosition, radarDirection, detectionRange, horizonlRange, verticalAngle);

std::atomic<double> simulationTime = 1.0;
double timeStep = 0.1;

std::atomic<int> TimeCheck = 0;
