#pragma once
#include <string>
#include "AttributeRangesManager.h"
#include "../BL/InterceptionSystem/InterceptorMissileArray.h"//בנתיים מערך

enum class MissileLoadTarget { EnemyArray, InterceptorAVL };

void loadMissiles(
    MissileLoadTarget target,
 InterceptorMissileArray* arr = nullptr, 
    AttributeRangesManager* enemyRangesManager = nullptr
);
