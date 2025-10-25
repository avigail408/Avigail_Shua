#include "KalmanFilter.h"
#include <Eigen/Dense>
#include <functional>//למחוק
#include <iostream>

KalmanFilter::KalmanFilter(int stateDim, int measurementDim)
    : stateDim(stateDim), measurementDim(measurementDim),
      x(Eigen::VectorXd::Zero(stateDim)),
      P(Eigen::MatrixXd::Identity(stateDim, stateDim)),
      Q(Eigen::MatrixXd::Identity(stateDim, stateDim)),
      R(Eigen::MatrixXd::Identity(measurementDim, measurementDim))
{}

void KalmanFilter::init(const Eigen::VectorXd& x0, const Eigen::MatrixXd& P0)
{
    x = x0;
    P = P0;
}

void KalmanFilter::setProcessModel(
    std::function<Eigen::VectorXd(const Eigen::VectorXd&, const Eigen::VectorXd&)> f,
    std::function<Eigen::MatrixXd(const Eigen::VectorXd&, const Eigen::VectorXd&)> F)
{
    this->f = f;
    this->F = F;
}

void KalmanFilter::setMeasurementModel(
    std::function<Eigen::VectorXd(const Eigen::VectorXd&)> h,
    std::function<Eigen::MatrixXd(const Eigen::VectorXd&)> H)
{
    this->h = h;
    this->H = H;
}

void KalmanFilter::setProcessNoise(const Eigen::MatrixXd& Q)
{
    this->Q = Q;
}

void KalmanFilter::setMeasurementNoise(const Eigen::MatrixXd& R)
{
    this->R = R;
}

void KalmanFilter::predict(const Eigen::VectorXd& u)
{
    // חיזוי מצב
    x = f ? f(x, u) : x;
    // Jacobian של מעבר
    Eigen::MatrixXd Fk = F ? F(x, u) : Eigen::MatrixXd::Identity(stateDim, stateDim);
    // חיזוי מטריצת שגיאה
    P = Fk * P * Fk.transpose() + Q;
}

void KalmanFilter::update(const Eigen::VectorXd& z)
{
    // חיזוי מדידה
    Eigen::VectorXd z_pred = h ? h(x) : x.head(measurementDim);
    
    // Jacobian של מדידה
    Eigen::MatrixXd Hk = H ? H(x) : Eigen::MatrixXd::Identity(measurementDim, stateDim);
    // בדיקה והדפסת מימדים

    Eigen::VectorXd y = z - z_pred;
    Eigen::MatrixXd S = Hk * P * Hk.transpose() + R;
    Eigen::MatrixXd K = P * Hk.transpose() * S.inverse();

    x = x + K * y;
    P = (Eigen::MatrixXd::Identity(stateDim, stateDim) - K * Hk) * P;
}

Eigen::VectorXd KalmanFilter::getState() const
{
    return x;
}

Eigen::MatrixXd KalmanFilter::getCovariance() const
{
    return P;
}

std::function<Eigen::VectorXd(const Eigen::VectorXd&)> KalmanFilter::getMeasurementFunction() const
{
    return h;
}
