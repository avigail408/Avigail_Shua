#pragma once
#include <unordered_map>
#include <shared_mutex>
#include "MissileData.h"
#include <memory>

class HashTableOfObject {
private:
    std::unordered_map<int, std::shared_ptr<MissileData>> hashTableLauncher;
    mutable std::shared_mutex tableMutex; 

public:
    void addMissile(int id, std::shared_ptr<MissileData> missileData);

    std::unordered_map<int, std::shared_ptr<MissileData>>& getAllMissiles();

    std::unordered_map<int, std::shared_ptr<MissileData>> getAllMissilesCopy() const;

    std::shared_ptr<MissileData> getMissileById(int id);

    std::shared_lock<std::shared_mutex> getSharedLock() const; 
    std::unique_lock<std::shared_mutex> getExclusiveLock();  
};
