// #pragma once
// #include <vector>
// #include <memory>
// #include "InterceptorMissile.h"

// class InterceptorMissileArray {
// public:
//     void insert(std::shared_ptr<InterceptorMissile> missile);
//     std::shared_ptr<InterceptorMissile> findBest(double minRange, double minAltitude) const;
//     void printAll() const;
//     const std::vector<std::shared_ptr<InterceptorMissile>>& getAll() const;
//     std::shared_ptr<InterceptorMissile> getById(int id) const; // הוסף שורה זו

// private:
//     std::vector<std::shared_ptr<InterceptorMissile>> missiles;
// };




#pragma once
#include <vector>
#include <memory>
#include <set>
#include <map>
#include "InterceptorMissile.h"

class InterceptorMissileArray
{
public:
    void insert(std::shared_ptr<InterceptorMissile> missile);
    std::shared_ptr<InterceptorMissile> findBest(double minRange, double minAltitude) const;
    void printAll() const;
    std::vector<std::shared_ptr<InterceptorMissile>> getAll() const;
    std::shared_ptr<InterceptorMissile> getById(int id) const;
    std::vector<std::shared_ptr<InterceptorMissile>> getAllById(int id) const;

private:
    struct MissileCompare
    {
        bool operator()(const std::shared_ptr<InterceptorMissile> &a, const std::shared_ptr<InterceptorMissile> &b) const;
    };
    std::multiset<std::shared_ptr<InterceptorMissile>, MissileCompare> missilesByBest;
      std::multimap<int, std::shared_ptr<InterceptorMissile>> missilesById;
};