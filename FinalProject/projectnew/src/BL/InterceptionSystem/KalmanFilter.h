#pragma once // מונע הכללה כפולה של הקובץ
#include <Eigen/Dense>
#include <functional>

class KalmanFilter
{
private:
    int stateDim;
    int measurementDim;

    Eigen::VectorXd x; // מצב
    Eigen::MatrixXd P; // מטריצת שגיאה
    Eigen::MatrixXd Q; // רעש תהליך
    Eigen::MatrixXd R; // רעש מדידה

    // פונקציות מעבר ומדידה (לא ליניאריות)
    std::function<Eigen::VectorXd(const Eigen::VectorXd &, const Eigen::VectorXd &)> f; // מעבר
    std::function<Eigen::MatrixXd(const Eigen::VectorXd &, const Eigen::VectorXd &)> F; // Jacobian של מעבר
    std::function<Eigen::VectorXd(const Eigen::VectorXd &)> h;                          // מדידה
    std::function<Eigen::MatrixXd(const Eigen::VectorXd &)> H;                          // Jacobian של מדידה

public:
    KalmanFilter(int stateDim, int measurementDim);

    void init(const Eigen::VectorXd &x0, const Eigen::MatrixXd &P0);

    void predict(const Eigen::VectorXd &u = Eigen::VectorXd());

    void update(const Eigen::VectorXd &z);

    Eigen::VectorXd getState() const;
    Eigen::MatrixXd getCovariance() const;

    void setProcessModel(std::function<Eigen::VectorXd(const Eigen::VectorXd &, const Eigen::VectorXd &)> f,
                         std::function<Eigen::MatrixXd(const Eigen::VectorXd &, const Eigen::VectorXd &)> F);

    void setMeasurementModel(std::function<Eigen::VectorXd(const Eigen::VectorXd &)> h,
                             std::function<Eigen::MatrixXd(const Eigen::VectorXd &)> H);

    void setProcessNoise(const Eigen::MatrixXd &Q);
    void setMeasurementNoise(const Eigen::MatrixXd &R);
    std::function<Eigen::VectorXd(const Eigen::VectorXd &)> getMeasurementFunction() const;
    Eigen::MatrixXd getProcessNoise() const { return Q; }
    Eigen::MatrixXd getMeasurementNoise() const { return R; }
};