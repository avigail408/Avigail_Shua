#include "MissileTracker.h"
#include <queue>
#include "KalmanFilter.h"
#include "../Utils/MissileUtils.h"
#include "../../DAL/Globals.h"
#include "../../DAL/AttributeRangesManager.h"
#include "../../GUI/Simulation.h"
#include "InterceptorMissileArray.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <sstream>
#include <mutex>
#include <cmath>
#include <optional>
#include <Eigen/Dense>
#include <vector>
#include <limits>
#include <thread>
#include <chrono>
struct InterceptResult
{
    double t_meet = std::numeric_limits<double>::max();
    Eigen::Vector3d meetPoint1;
    Eigen::Vector3d meetPoint2;
    double azimuth = 0;
    double elevation = 0;
    int interceptorId = -1;
    bool found = false;
};

Eigen::Vector3d calcPosition(const Eigen::Vector3d &r0, const Eigen::Vector3d &v0, const Eigen::Vector3d &a0, double t)
{
    return r0 + v0 * t + 0.5 * a0 * t * t;
}

void simulateParabolicFlight(const Eigen::Vector3d &r0,
                             const Eigen::Vector3d &v0,
                             const Eigen::Vector3d &a,
                             double dt,
                             int missileId,
                             double azimuth,
                             double elevation)
{
    Eigen::Vector3d pos = r0;
    double t = 0;

    // שמור את כל הנקודות של המסלול
    std::vector<Eigen::Vector3d> trajectory;

    while (pos.norm() > EARTHRADIUS)
    {
        trajectory.push_back(pos);
        t += dt;
        pos = calcPosition(r0, v0, a, t);
    }

    for (const auto &p : trajectory)
    {
        Eigen::Vector3d geo = cartesianToGeo(p);
        simulation(geo, missileId, typeObject::interceptor);
    }
}

Eigen::VectorXd simplifyEnemyToGravityOnly(const Eigen::VectorXd &enemy_state, double t_react)
{
    Eigen::Vector3d pos = enemy_state.segment<3>(0);
    Eigen::Vector3d vel = enemy_state.segment<3>(3);
    Eigen::Vector3d acc = enemy_state.segment<3>(6);

    Eigen::Vector3d shiftedPos = pos + vel * t_react + 0.5 * acc * t_react * t_react;
    double r = shiftedPos.norm();
    Eigen::Vector3d gravityDir = -shiftedPos.normalized();
    double g = G * EARTH_MASS / (r * r);
    Eigen::Vector3d gravityAcc = g * gravityDir;
    Eigen::VectorXd shifted_state = enemy_state;
    shifted_state.segment<3>(0) = shiftedPos;
    shifted_state.segment<3>(3) = vel;
    shifted_state.segment<3>(6) = gravityAcc;

    return shifted_state;
}

Eigen::MatrixXd computeProcessNoise(double dt)
{
    Eigen::MatrixXd Q = Eigen::MatrixXd::Zero(stateDim, stateDim);

    double dt2 = dt * dt;
    double dt3 = dt2 * dt;
    double dt4 = dt3 * dt;

    double accVar = sigma_acc * sigma_acc;

    Q.block<3, 3>(0, 0) = Eigen::Matrix3d::Identity() * (accVar * dt4 / 4.0);
    Q.block<3, 3>(3, 3) = Eigen::Matrix3d::Identity() * (accVar * dt2);
    Q.block<3, 3>(6, 6) = Eigen::Matrix3d::Identity() * accVar;

    Q.block<3, 3>(0, 3) = Eigen::Matrix3d::Identity() * (accVar * dt3 / 2.0);
    Q.block<3, 3>(3, 0) = Q.block<3, 3>(0, 3);

    Q.block<3, 3>(0, 6) = Eigen::Matrix3d::Identity() * (accVar * dt2 / 2.0);
    Q.block<3, 3>(6, 0) = Q.block<3, 3>(0, 6);

    Q.block<3, 3>(3, 6) = Eigen::Matrix3d::Identity() * (accVar * dt);
    Q.block<3, 3>(6, 3) = Q.block<3, 3>(3, 6);

    return Q;
}

bool solveQuadratic(double A, double B, double C, double &t_hit)
{
    double discriminant = B * B - 4 * A * C;
    if (discriminant < 0)
        return false;
    double sqrt_disc = std::sqrt(discriminant);
    double t1 = (-B + sqrt_disc) / (2 * A);
    double t2 = (-B - sqrt_disc) / (2 * A);
    t_hit = -1;
    if (t1 > 0 && t2 > 0)
        t_hit = std::min(t1, t2);
    else if (t1 > 0)
        t_hit = t1;
    else if (t2 > 0)
        t_hit = t2;
    return t_hit > 0;
}

bool analyticIntercept(
    const Eigen::VectorXd &enemy_state,
    const Eigen::Vector3d &r0_2, const Eigen::Vector3d &v0_2, const Eigen::Vector3d &a0_2,
    double explosionRadius,
    double &t_meet,
    Eigen::Vector3d &meetPoint1,
    Eigen::Vector3d &meetPoint2)
{
    Eigen::Vector3d r0_1 = enemy_state.segment<3>(0);
    Eigen::Vector3d v0_1 = enemy_state.segment<3>(3);
    Eigen::Vector3d a0_1 = enemy_state.segment<3>(6);

    Eigen::Vector3d dr0 = r0_1 - r0_2;
    Eigen::Vector3d dv0 = v0_1 - v0_2;
    Eigen::Vector3d da = a0_1 - a0_2;

    double A = 0.25 * da.dot(da);
    double B = da.dot(dv0);
    double C = dv0.dot(dv0) + da.dot(dr0);
    double D = 2.0 * dv0.dot(dr0);
    double E = dr0.dot(dr0) - explosionRadius * explosionRadius;

    if (std::abs(A) < 1e-8)
    {
        double t;
        if (!solveQuadratic(C, D, E, t))
        {
            return false;
        }
        t_meet = t;
        meetPoint1 = calcPosition(r0_1, v0_1, a0_1, t);
        meetPoint2 = calcPosition(r0_2, v0_2, a0_2, t);

        return true;
    }

    Eigen::VectorXd coeffs(5);
    coeffs << A, B, C, D, E;
    coeffs /= A;
    Eigen::Matrix4d companion = Eigen::Matrix4d::Zero();
    companion(1, 0) = 1.0;
    companion(2, 1) = 1.0;
    companion(3, 2) = 1.0;
    companion.col(3) = -coeffs.segment<4>(1);

    Eigen::EigenSolver<Eigen::Matrix4d> solver(companion);
    Eigen::VectorXcd roots = solver.eigenvalues();

    double min_time_threshold = 1e-3; // אולי אפילו קטן יותר
    double t_intercept = -1;

    double minDist = std::numeric_limits<double>::max();

    for (int i = 0; i < roots.size(); ++i)
    {
        if (std::abs(roots[i].imag()) < 1e-6 && roots[i].real() >= min_time_threshold)
        {
            double t = roots[i].real();
            Eigen::Vector3d mp1 = calcPosition(r0_1, v0_1, a0_1, t);
            Eigen::Vector3d mp2 = calcPosition(r0_2, v0_2, a0_2, t);
            double dist = (mp1 - mp2).norm();

            if (dist < minDist)
                minDist = dist;
            if (dist <= explosionRadius && (t_intercept < 0 || t < t_intercept))
                t_intercept = t;
        }
    }

    if (t_intercept > 0)
    {
        t_meet = t_intercept;
        meetPoint1 = calcPosition(r0_1, v0_1, a0_1, t_meet);
        meetPoint2 = calcPosition(r0_2, v0_2, a0_2, t_meet);

        return true;
    }

    return false;
}

void processSampledInterceptors(
    int missileIdx,
    const Eigen::VectorXd &enemy_state,
    std::vector<InterceptResult> &sampledResults,
    std::vector<std::mutex> &mutexes,
    int resultIdx)
{
    const auto &m = interceptorManager.getAll()[missileIdx];
    double initialSpeed = m->getVelocity().norm();
    Eigen::Vector3d positioncart = geoToCartesian(m->getPosition().x(), m->getPosition().y(), m->getPosition().z());
    double mass_initial = m->getMass();
    double mass_final = mass_initial - m->getFuelMass();
    double mass_avg = (mass_initial + mass_final) / 2.0;
    double distanceFromCenter = positioncart.norm();
    Eigen::Vector3d gravityDirection = -positioncart.normalized();
    Eigen::Vector3d gravityForce = ForceCalculator::calculateGravityForce(
        gravityDirection, mass_avg, distanceFromCenter);
    Eigen::Vector3d a_avg = gravityForce / mass_avg;
    LocalFrame frame = getLocalFrame();
    Eigen::Vector3d up = frame.up;
    Eigen::Vector3d north = frame.north;
    Eigen::Vector3d east = frame.east;

    InterceptResult localBest;
    double t_react = m->getReactionTime();

    for (int azimuth = 0; azimuth < Azimuth; azimuth += angleStep)
    {
        for (int elevation = 0; elevation <= Elevation; elevation += angleStep)
        {

            Eigen::Vector3d direction = azElToDirection(azimuth, elevation, north, east, up);
            Eigen::Vector3d v_interceptor = initialSpeed * direction;

            Eigen::VectorXd enemy_state_shifted = simplifyEnemyToGravityOnly(enemy_state, t_react);

            double t_meet;
            Eigen::Vector3d meetPoint1, meetPoint2;

            bool found = analyticIntercept(
                enemy_state_shifted,
                positioncart, v_interceptor, a_avg,
                m->getImpactRadius(),
                t_meet, meetPoint1, meetPoint2);

            if (found)
            {
                t_meet += t_react;
                if (!localBest.found || t_meet < localBest.t_meet)
                {
                    localBest.t_meet = t_meet;
                    localBest.meetPoint1 = meetPoint1;
                    localBest.meetPoint2 = meetPoint2;
                    localBest.azimuth = azimuth;
                    localBest.elevation = elevation;
                    localBest.interceptorId = m->getID();
                    localBest.found = true;
                }
            }
        }
    }
    if (localBest.found)
    {
        std::lock_guard<std::mutex> lock(mutexes[resultIdx]);
        sampledResults[resultIdx] = localBest;
    }
}

void Interceptor(const Eigen::VectorXd &enemy_state)
{
    if (enemy_state.size() < 9)
    {
        std::cerr << "enemy_state must have at least 9 elements (pos, vel, acc)\n";
        return;
    }

    int numMissiles = interceptorManager.getAll().size();
    int numThreads = std::min(numThreadsOfinterceptor, numMissiles);
    if (numThreads < 1)
        return;

    std::vector<InterceptResult> sampledResults(numThreads);
    std::vector<std::mutex> mutexes(numThreads);
    std::vector<std::thread> threads;

    for (int t = 0; t < numThreads; t++)
    {
        int missileIdx;
        if (numThreads == 1)
            missileIdx = numMissiles / 2;

        else
            missileIdx = static_cast<int>(std::round((double)t * (numMissiles - 1) / (numThreads - 1)));

        threads.emplace_back(processSampledInterceptors, missileIdx,
                             std::cref(enemy_state),
                             std::ref(sampledResults), std::ref(mutexes), t);
    }
    for (auto &th : threads)
        th.join();

    double minTime = std::numeric_limits<double>::max();
    InterceptResult *bestSample = nullptr;
    for (int i = 0; i < numThreads; i++)
    {
        if (sampledResults[i].found && sampledResults[i].t_meet < minTime)
        {
            minTime = sampledResults[i].t_meet;
            bestSample = &sampledResults[i];
        }
    }

    if (!bestSample)
    {
        std::cout << "No valid intercept found in sampled missiles.\n";
        return;
    }

    Eigen::Vector3d interceptPoint = bestSample->meetPoint2;
    double altitude = interceptPoint.norm() - EARTHRADIUS;
    double range = (interceptPoint - radarCartesian).norm();

    auto bestMissile = interceptorManager.findBest(range, altitude);
    if (bestMissile)
    {
        Eigen::Vector3d positioncart = geoToCartesian(bestMissile->getPosition().x(), bestMissile->getPosition().y(), bestMissile->getPosition().z());
        Eigen::Vector3d direction = (interceptPoint - positioncart).normalized();
        double azimuth = std::atan2(direction.y(), direction.x()) * 180.0 / M_PI;
        double elevation = std::atan2(direction.z(), direction.head<2>().norm()) * 180.0 / M_PI;

        Eigen::Vector3d optimalInterceptPoint = cartesianToGeo(interceptPoint);
        simulation(optimalInterceptPoint, 100, typeObject::kalman); // נקו אופטימלית
        auto missile = createMissile(nullptr, &interceptorManager, true, bestMissile->getID(), azimuth, elevation);
        auto missileData = std::make_shared<MissileData>(missile, simulationTime, true);
        advanceMissile(missileData, typeObject::interceptor);
    }
    else
        std::cout << "No suitable interceptor found for range/altitude.\n";
}

Eigen::Vector3d calculateGroundImpact(const Eigen::VectorXd &state, int id)
{
    std::cout << "Calculating ground impact for ****************missile ID: " << id << "\n";
    Eigen::Vector3d r0 = state.segment<3>(0);
    Eigen::Vector3d v0 = state.segment<3>(3);
    Eigen::Vector3d a = state.segment<3>(6);

    Eigen::Vector3d er = r0.normalized();

    double v_r = v0.dot(er);
    double a_r = a.dot(er);
    double R0 = r0.norm();

    double A = 0.5 * a_r;
    double B = v_r;
    double C = R0 - EARTHRADIUS;

    double t_hit;
    if (!solveQuadratic(A, B, C, t_hit))
    {
        std::cout << "No real impact: trajectory does not intersect ground.\n";
    }

    Eigen::Vector3d r_hit = calcPosition(r0, v0, a, t_hit);
    Eigen::Vector3d geofell = cartesianToGeo(r_hit);
    return geofell;
    // simulation(geofell, id, typeObject::ground);
}

// עם קפיצות ב"ה עובבבבבבבבבדדדדדדד
void missileTracker(int id, HashRadarObjects &hashRadarObjects, HashThreadManager &hashThreadManager)
{

    KalmanFilter kalman(stateDim, measurementDim);

    Eigen::VectorXd x0 = Eigen::VectorXd::Zero(stateDim);
    Eigen::MatrixXd P0 = Eigen::MatrixXd::Identity(stateDim, stateDim) * 100;
    kalman.init(x0, P0);

    Eigen::MatrixXd Q = Eigen::MatrixXd::Zero(stateDim, stateDim);
    Q.block<3, 3>(0, 0) = Eigen::Matrix3d::Identity() * (sigma_pos * sigma_pos);
    Q.block<3, 3>(3, 3) = Eigen::Matrix3d::Identity() * (sigma_vel * sigma_vel);
    Q.block<3, 3>(6, 6) = Eigen::Matrix3d::Identity() * (sigma_acc * sigma_acc);

    Eigen::MatrixXd R = Eigen::MatrixXd::Zero(measurementDim, measurementDim);
    R(0, 0) = sigma_range * sigma_range;
    R(1, 1) = sigma_azimuth * sigma_azimuth;
    R(2, 2) = sigma_elevation * sigma_elevation;
    R(3, 3) = sigma_rv * sigma_rv;

    kalman.setProcessNoise(Q);
    kalman.setMeasurementNoise(R);

    kalman.setProcessModel(
        [](const Eigen::VectorXd &x, const Eigen::VectorXd &u)
        {
            double dt = u[0];
            Eigen::VectorXd x_new = x;
            x_new.segment<3>(0) += x.segment<3>(3) * dt + 0.5 * x.segment<3>(6) * dt * dt;
            x_new.segment<3>(3) += x.segment<3>(6) * dt;
            return x_new;
        },
        [](const Eigen::VectorXd &x, const Eigen::VectorXd &u)
        {
            double dt = u[0];
            Eigen::MatrixXd F = Eigen::MatrixXd::Identity(stateDim, stateDim);
            F(0, 3) = dt;
            F(1, 4) = dt;
            F(2, 5) = dt;
            F(0, 6) = 0.5 * dt * dt;
            F(1, 7) = 0.5 * dt * dt;
            F(2, 8) = 0.5 * dt * dt;
            F(3, 6) = dt;
            F(4, 7) = dt;
            F(5, 8) = dt;
            return F;
        });

    kalman.setMeasurementModel(
        [](const Eigen::VectorXd &x)
        {
            Eigen::Vector3d pos = x.segment<3>(0);
            Eigen::Vector3d vel = x.segment<3>(3);

            Eigen::Vector3d rel = pos - radarCartesian;

            double range = rel.norm();
            double azimuth = std::atan2(rel.y(), rel.x());
            double elevation = std::atan2(rel.z(), std::sqrt(rel.x() * rel.x() + rel.y() * rel.y()));
            double radial = (range > 1e-6) ? rel.dot(vel) / range : 0.0;

            Eigen::VectorXd z(4);
            z << range, azimuth, elevation, radial;
            return z;
        },

        [](const Eigen::VectorXd &x)
        {
            Eigen::MatrixXd H = Eigen::MatrixXd::Zero(measurementDim, stateDim);
            Eigen::Vector3d pos = x.segment<3>(0);
            Eigen::Vector3d vel = x.segment<3>(3);
            Eigen::Vector3d rel = pos - radarCartesian;

            double px = rel.x(), py = rel.y(), pz = rel.z();
            double vx = vel.x(), vy = vel.y(), vz = vel.z();

            double r2 = px * px + py * py + pz * pz;
            double r = std::sqrt(r2);
            double rho2 = px * px + py * py;
            double rho = std::sqrt(rho2);

            if (r > 1e-6)
                H.block<1, 3>(0, 0) << px / r, py / r, pz / r;

            if (rho2 > 1e-6)
                H.block<1, 3>(1, 0) << -py / rho2, px / rho2, 0;

            if (r2 > 1e-6 && rho > 1e-6)
                H.block<1, 3>(2, 0) << -px * pz / (r2 * rho),
                    -py * pz / (r2 * rho),
                    rho / r2;

            if (r > 1e-6)
            {
                double dot = px * vx + py * vy + pz * vz;
                H(3, 0) = (vx * r - px * dot / r) / r2;
                H(3, 1) = (vy * r - py * dot / r) / r2;
                H(3, 2) = (vz * r - pz * dot / r) / r2;

                H.block<1, 3>(3, 3) << px / r, py / r, pz / r;
            }

            return H;
        });

    bool kalmanInitialized = false;
    double lastTimestamp = 0.0;
    std::chrono::steady_clock::time_point lastPredictionTime;
    bool predictionTimeInitialized = false;

    std::queue<RadarObjects> &predictionQueue = hashThreadManager.getPositionQueue(id);

    double prevVariance = -1;
    int stableCount = 0;
    const double VARIANCE_DELTA = 0.1;
    bool stopTracking = false;
    double measurementNoiseSum = sigma_range * sigma_range +
                                 sigma_azimuth * sigma_azimuth +
                                 sigma_elevation * sigma_elevation +
                                 sigma_rv * sigma_rv;
    const double VARIANCE_FACTOR = 1.0;
    // while (!stopTracking)

    while (true)
    {
        hashRadarObjects.popUpToNObjects(id, 3 - predictionQueue.size(), predictionQueue);
      

        if (!kalmanInitialized && predictionQueue.size() >= 3)
        {
            RadarObjects p1 = predictionQueue.front();
            predictionQueue.pop();
            RadarObjects p2 = predictionQueue.front();
            predictionQueue.pop();
            RadarObjects p3 = predictionQueue.front();
            predictionQueue.pop();

            double t1 = p1.getTimestamp();
            double t2 = p2.getTimestamp();
            double t3 = p3.getTimestamp();

            double dt1 = t2 - t1;
            double dt2 = t3 - t2;

            if (std::abs(dt1) < 1e-4 || std::abs(dt2) < 1e-4)
                continue;

            Eigen::Vector3d pos1 = convertFromAzimuthElevation(p1.getAzimuthDeg(), p1.getElevationDeg(), p1.getRange());
            Eigen::Vector3d pos2 = convertFromAzimuthElevation(p2.getAzimuthDeg(), p2.getElevationDeg(), p2.getRange());
            Eigen::Vector3d pos3 = convertFromAzimuthElevation(p3.getAzimuthDeg(), p3.getElevationDeg(), p3.getRange());

            std::cout << "[Kalman] geoposition: "
                      << cartesianToGeo(pos1).transpose() << "  "
                      << cartesianToGeo(pos2).transpose() << "  "
                      << cartesianToGeo(pos3).transpose() << std::endl;

            Eigen::Vector3d v1 = (pos2 - pos1) / dt1;
            Eigen::Vector3d v2 = (pos3 - pos2) / dt2;
            Eigen::Vector3d a = (v2 - v1) / dt2;
            Eigen::VectorXd x0_init = Eigen::VectorXd::Zero(stateDim);
            x0_init.segment<3>(0) = pos3;
            x0_init.segment<3>(3) = v2;
            x0_init.segment<3>(6) = a;

            kalman.init(x0_init, P0);
            simulation(cartesianToGeo(pos3), id, typeObject::kalman); // נקודת התחלה של קלמן
            kalmanInitialized = true;
            lastTimestamp = t3;

            std::this_thread::sleep_for(std::chrono::milliseconds(sleepTimePrediction));
            continue;
        }

        if (!kalmanInitialized || predictionQueue.empty())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(sleepTimePrediction));
            continue;
        }

        if (kalmanInitialized && predictionQueue.empty())
        {
            if (!predictionTimeInitialized)
                lastPredictionTime = std::chrono::steady_clock::now();

            auto now = std::chrono::steady_clock::now();
            double dt = std::chrono::duration<double>(now - lastPredictionTime).count();
            Eigen::VectorXd u(1);

            u << dt;

            kalman.setProcessNoise(computeProcessNoise(dt));

            kalman.predict(u);
            //

            lastPredictionTime = now;
            Eigen::MatrixXd P = kalman.getCovariance();
            double variance = P.trace();
            std::cout << "[Kalman] predictionQueue=empty()  Variance = " << variance << std::endl;
            Eigen::Vector3d geoPosition = cartesianToGeo(kalman.getState().segment<3>(0));
            simulation(geoPosition, id, typeObject::kalman);

            if (std::abs(variance - prevVariance) < VARIANCE_DELTA)
                stableCount++;
            else
                stableCount = 0;
            prevVariance = variance;
            if (variance < VARIANCE_FACTOR * measurementNoiseSum)
                stopTracking = true;

            std::this_thread::sleep_for(std::chrono::milliseconds(sleepTimePrediction));
            continue;
        }

        RadarObjects meas = predictionQueue.front();
        predictionQueue.pop();
        double currentTimestamp = meas.getTimestamp();
        double dt = currentTimestamp - lastTimestamp;

        if (dt <= 1e-4)
            continue;

        kalman.setProcessNoise(computeProcessNoise(dt));

        Eigen::VectorXd u(1);
        u << dt;
        kalman.predict(u);

        Eigen::VectorXd measurement(4);
        measurement << meas.getRange(),
            meas.getAzimuthDeg() * M_PI / 180.0,
            meas.getElevationDeg() * M_PI / 180.0,
            meas.getRedialVelocity();
        Eigen::VectorXd x_predicted = kalman.getState();

        kalman.update(measurement);
        // debugKalmanNoise(kalman.getCovariance(),       // P אחרי update
        //                  kalman.getProcessNoise(),     // Q
        //                  kalman.getMeasurementNoise(), // R
        //                  measurement,                  // המדידה הנוכחית
        //                  x_predicted);                 // החיזוי לפני update

        lastTimestamp = currentTimestamp;
        lastPredictionTime = std::chrono::steady_clock::now();
        predictionTimeInitialized = true;

        Eigen::MatrixXd P = kalman.getCovariance();
        double variance = P.trace();

        std::cout << "[Kalman] Total Variance = " << variance << std::endl;
        Eigen::VectorXd state = kalman.getState();
        Eigen::Vector3d pos = state.segment<3>(0);
        Eigen::Vector3d geoPosition = cartesianToGeo(pos);

        simulation(geoPosition, id, typeObject::kalman);

        if (prevVariance > 0 && std::abs(variance - prevVariance) < VARIANCE_DELTA)
            stableCount++;
        else
            stableCount = 0;
        prevVariance = variance;
        if (variance < VARIANCE_FACTOR * measurementNoiseSum)
            stopTracking = true;

        std::cout << "QUEUE SIZE: " << predictionQueue.size() << std::endl;

        std::this_thread::sleep_for(std::chrono::milliseconds(sleepTimePrediction));
    }

    Eigen::Vector3d fell = calculateGroundImpact(kalman.getState(), id);
    if (popMap.isPopulated(fell.x(), fell.y()))
    {
        std::cout << "Missile ID: " << id << " fell at: " << fell.transpose() << std::endl;
        // Interceptor(kalman.getState());
    }
    else
    {
        std::cout << "Missile ID: " << id << " did not hit the ground.\n";
    }
}
