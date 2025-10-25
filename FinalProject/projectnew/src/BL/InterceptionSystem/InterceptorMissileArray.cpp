// #include "InterceptorMissileArray.h"
// #include <algorithm>
// #include <iostream>

// namespace {
//     bool missileLess(const std::shared_ptr<InterceptorMissile>& a, const std::shared_ptr<InterceptorMissile>& b) {
//         if (a->getReactionTime() != b->getReactionTime())
//             return a->getReactionTime() < b->getReactionTime();
//         if (a->getMaxRange() != b->getMaxRange())
//             return a->getMaxRange() < b->getMaxRange();
//         return a->getMaxAltitude() < b->getMaxAltitude();
//     }
// }

// void InterceptorMissileArray::insert(std::shared_ptr<InterceptorMissile> missile) {
//     auto index = std::lower_bound(
//         missiles.begin(), missiles.end(), missile, missileLess
//     );
//     missiles.insert(index, missile);
// }

// std::shared_ptr<InterceptorMissile> InterceptorMissileArray::findBest(double minRange, double minAltitude) const {
//     for (const auto& m : missiles) {
//         if (m->getMaxRange() >= minRange && m->getMaxAltitude() >= minAltitude)
//             return m;
//     }
//     return nullptr;
// }

// void InterceptorMissileArray::printAll() const {
//     for (const auto& m : missiles) {
//         std::cout << "ID: " << m->getID()
//                   << ", Reaction Time: " << m->getReactionTime()
//                   << ", Max Range: " << m->getMaxRange()
//                   << ", Max Altitude: " << m->getMaxAltitude()
//                   << std::endl;
//     }
// }

// const std::vector<std::shared_ptr<InterceptorMissile>>& InterceptorMissileArray::getAll() const {
//     return missiles;
// }

// std::shared_ptr<InterceptorMissile> InterceptorMissileArray::getById(int id) const {
//     for (const auto& m : missiles) {
//         if (m->getID() == id)
//             return m;
//     }
//     return nullptr;
// }


#include "InterceptorMissileArray.h"
#include <iostream>

bool InterceptorMissileArray::MissileCompare::operator()(
    const std::shared_ptr<InterceptorMissile>& a,
    const std::shared_ptr<InterceptorMissile>& b) const
{
    if (a->getReactionTime() != b->getReactionTime())
        return a->getReactionTime() < b->getReactionTime();
    if (a->getMaxRange() != b->getMaxRange())
        return a->getMaxRange() < b->getMaxRange();
    if (a->getMaxAltitude() != b->getMaxAltitude())
        return a->getMaxAltitude() < b->getMaxAltitude();
    return a->getID() < b->getID();
}

void InterceptorMissileArray::insert(std::shared_ptr<InterceptorMissile> missile) {
    missilesByBest.insert(missile);
    missilesById.insert({missile->getID(), missile});
}

std::shared_ptr<InterceptorMissile> InterceptorMissileArray::findBest(double minRange, double minAltitude) const {
    for (const auto& m : missilesByBest) {
        if (m->getMaxRange() >= minRange && m->getMaxAltitude() >= minAltitude)
            return m;
    }
    return nullptr;
}

void InterceptorMissileArray::printAll() const {
    for (const auto& m : missilesByBest) {
        std::cout << "ID: " << m->getID()
                  << ", Reaction Time: " << m->getReactionTime()
                  << ", Max Range: " << m->getMaxRange()
                  << ", Max Altitude: " << m->getMaxAltitude()
                  << std::endl;
    }
}

std::vector<std::shared_ptr<InterceptorMissile>> InterceptorMissileArray::getAll() const {
    return std::vector<std::shared_ptr<InterceptorMissile>>(missilesByBest.begin(), missilesByBest.end());
}

std::shared_ptr<InterceptorMissile> InterceptorMissileArray::getById(int id) const {
    auto range = missilesById.equal_range(id);
    if (range.first != range.second)
        return range.first->second;
    return nullptr;
}

std::vector<std::shared_ptr<InterceptorMissile>> InterceptorMissileArray::getAllById(int id) const {
    std::vector<std::shared_ptr<InterceptorMissile>> result;
    auto range = missilesById.equal_range(id);
    for (auto it = range.first; it != range.second; ++it)
        result.push_back(it->second);
    return result;
}