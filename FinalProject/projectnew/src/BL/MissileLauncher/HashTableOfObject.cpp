#include "HashTableOfObject.h"

void HashTableOfObject::addMissile(int id, std::shared_ptr<MissileData> missileData) {
    std::unique_lock<std::shared_mutex> lock(tableMutex); 
    hashTableLauncher[id] = missileData;
}

std::unordered_map<int, std::shared_ptr<MissileData>>& HashTableOfObject::getAllMissiles() {
    return hashTableLauncher; 
}

std::unordered_map<int, std::shared_ptr<MissileData>> HashTableOfObject::getAllMissilesCopy() const {
    std::shared_lock<std::shared_mutex> lock(tableMutex); 
    return hashTableLauncher; 
}

std::shared_ptr<MissileData> HashTableOfObject::getMissileById(int id) {
    std::shared_lock<std::shared_mutex> lock(tableMutex);
    auto it = hashTableLauncher.find(id);
    if (it != hashTableLauncher.end()) {
        return it->second;
    }
    throw std::out_of_range("Missile ID not found");
}

std::shared_lock<std::shared_mutex> HashTableOfObject::getSharedLock() const {
    return std::shared_lock<std::shared_mutex>(tableMutex);
}

std::unique_lock<std::shared_mutex> HashTableOfObject::getExclusiveLock() {
    return std::unique_lock<std::shared_mutex>(tableMutex);
}
