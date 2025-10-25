#include "MissileUtils.h"
#include <random>

#include "../../GUI/Simulation.h"
#include "../Radar/Radar.h"

// יצירת מערכת מקומית (מסגרת) לפי כיוון נתון
LocalFrame getLocalFrame(const Eigen::Vector3d &direction)
{
    LocalFrame frame;
    Eigen::Vector3d dir = direction;

    if (dir.isZero(1e-6))
        dir = radarDirection; // ברירת מחדל לכיוון המכ"ם

    // הגדרה פשוטה שתואמת את cartesianToAzElRange
    frame.north = Eigen::Vector3d(0, 1, 0); // צפון = y
    frame.east  = Eigen::Vector3d(1, 0, 0); // מזרח = x
    frame.up    = Eigen::Vector3d(0, 0, 1); // מעלה = z

    return frame;
}

// המרת אזימוט ואלבציה לוקטור כיוון במערכת המקומית
Eigen::Vector3d azElToDirection(double azimuthDeg, double elevationDeg,
                                const Eigen::Vector3d &north,
                                const Eigen::Vector3d &east,
                                const Eigen::Vector3d &up)
{
    double azimuthRad = DEG_TO_RAD(azimuthDeg);
    double elevationRad = DEG_TO_RAD(elevationDeg);

    // תיקון: החלפת sin/cos עבור east/north
    Eigen::Vector3d direction =
        std::cos(elevationRad) * (std::sin(azimuthRad) * east + std::cos(azimuthRad) * north) +
        std::sin(elevationRad) * up;

    return direction.normalized();
}

// פונקציה להגרלת מספר בטווח
double randomDouble(double a, double b)
{
    double min = std::min(a, b);
    double max = std::max(a, b);
    if (min == max)
        return min;
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(min, max);
    return dis(gen);
}

// המרה מנקודת מקור ומערכת כיוונים למיקום במרחב לפי אזימוט, אלבציה ומרחק
Eigen::Vector3d convertFromAzimuthElevation(double azimuthDeg,
                                            double elevationDeg,
                                            double distance,
                                            const Eigen::Vector3d *originPtr,
                                            const Eigen::Vector3d *directionPtr)
{
    const Eigen::Vector3d &origin = originPtr ? *originPtr : radarCartesian;
    Eigen::Vector3d dir = directionPtr ? *directionPtr : radarDirection;
    LocalFrame frame = getLocalFrame(dir);

   
    Eigen::Vector3d direction = azElToDirection(azimuthDeg, elevationDeg, frame.north, frame.east, frame.up);

    return origin + direction * distance;
}

// המרות בין קרטזי לגאוגרפי - שימושי לנתוני מזג אוויר
Eigen::Vector3d cartesianToGeo(const Eigen::Vector3d &pos)
{
    double r = pos.norm();
    double lat = std::asin(pos.z() / r) * 180.0 / M_PI;
    double lon = std::atan2(pos.y(), pos.x()) * 180.0 / M_PI;
    double height = r - EARTHRADIUS;
    return Eigen::Vector3d(lat, lon, height);
}

Eigen::Vector3d geoToCartesian(double latitude, double longitude, double heightAboveGround)
{
    double latitudeRad = DEG_TO_RAD(latitude);
    double longitudeRad = DEG_TO_RAD(longitude);
    double r = EARTHRADIUS + heightAboveGround;

    double x = r * std::cos(latitudeRad) * std::cos(longitudeRad);
    double y = r * std::cos(latitudeRad) * std::sin(longitudeRad);
    double z = r * std::sin(latitudeRad);

    return Eigen::Vector3d(x, y, z);
}

// המרת מיקום טיל (קרטזי) לזוויות אזימוט, אלבציה ומרחק מהמכ"ם
void cartesianToAzElRange(const Eigen::Vector3d &pos, const Eigen::Vector3d &radarCartesian,
                          double &azimuthDeg, double &elevationDeg, double &range)
{
    Eigen::Vector3d rel = pos - radarCartesian;
    range = rel.norm();

    double azimuthRad = std::atan2(rel.x(), rel.y());
    double elevationRad = std::asin(rel.z() / range);

    azimuthDeg = azimuthRad * 180.0 / M_PI;
    elevationDeg = elevationRad * 180.0 / M_PI;
}

std::shared_ptr<Missile> createMissile(
    AttributeRangesManager *enemyRangesManager,
    InterceptorMissileArray *interceptorArray,
    bool isInterceptor,
    int idMissile,
    double launchAzimuth,
    double launchElevation)
{
    if (!isInterceptor)
    {
        int index = static_cast<int>(randomDouble(0, enemyRangesManager->getNumTypes()));
        const AttributeRanges &ranges = enemyRangesManager->getRangesById(index);
        std::vector<double> attributes;
        for (const auto &range : ranges)
            attributes.push_back(randomDouble(range.first, range.second));

        int id = attributes[0];
        double mass = attributes[1];
        double fuelMass = attributes[2];
        double fuelBurnRate = attributes[3];
        double exhaustVelocity = attributes[4];
        double crossSectionArea = attributes[5];
        double wingArea = attributes[6];
        double angleOfAttack = attributes[7];
        double dragCoefficient = attributes[8];
        double liftCoefficient = attributes[9];
        double radarSignature = attributes[10];
        double initialSpeed = attributes[11];
        //double range = attributes[12];

        double maxDetectionHeight = detectionRange * std::sin(verticalAngle * M_PI / 180.0);
        double detectionDistance = detectionRange;
        double detectionAzimuth = randomDouble(-horizonlRange / 2, horizonlRange / 2);
        double detectionElevation = verticalAngle;
        Eigen::Vector3d detectedPosition = convertFromAzimuthElevation(detectionAzimuth, detectionElevation, detectionDistance);
        // עדכון גובה אמיתי מעל הקרקע
        Eigen::Vector3d geoDetected = cartesianToGeo(detectedPosition);
        geoDetected.z() = maxDetectionHeight;
        detectedPosition = geoToCartesian(geoDetected.x(), geoDetected.y(), geoDetected.z());

        Eigen::Vector3d velocityDown(0, 0, initialSpeed);
        simulation(cartesianToGeo(detectedPosition), id, typeObject::ground);
        return std::make_shared<Missile>(id, detectedPosition, velocityDown, mass, fuelMass, fuelBurnRate,
                                         exhaustVelocity, crossSectionArea, wingArea, angleOfAttack, dragCoefficient,
                                         liftCoefficient, radarSignature);
    }

    if (!interceptorArray)
        throw std::invalid_argument("Missing InterceptorMissileArray for interceptor missile.");
    auto baseMissile = interceptorArray->getById(idMissile);
    if (!baseMissile)
        throw std::invalid_argument("Interceptor missile with given ID not found.");

    double initialSpeed = baseMissile->getVelocity().norm();
    LocalFrame frame = getLocalFrame();

    Eigen::Vector3d direction = azElToDirection(launchAzimuth, launchElevation, frame.north, frame.east, frame.up);

    Eigen::Vector3d initialVelocity = direction * initialSpeed;

    auto missile = std::make_shared<InterceptorMissile>(
        baseMissile->getID(),
        baseMissile->getPosition(),
        initialVelocity,
        baseMissile->getMass(),
        baseMissile->getFuelMass(),
        baseMissile->getFuelBurnRate(),
        baseMissile->getExhaustVelocity(),
        baseMissile->getCrossSectionArea(),
        baseMissile->getWingArea(),
        baseMissile->getAngleOfAttack(),
        baseMissile->getDragCoefficient(),
        baseMissile->getLiftCoefficient(),
        baseMissile->getRadarSignature(),
        baseMissile->getImpactRadius(),
        baseMissile->getMaxAltitude(),
        baseMissile->getMaxRange(),
        baseMissile->getReactionTime());
    return missile;
}

// עדכון טיל - מיקום, מהירות, השפעות מזג אוויר, ומדמה
void advanceMissile(std::shared_ptr<MissileData> missileData, typeObject type)
{
    auto missileLock = missileData->getExclusiveLock();

    if (missileData->getStatus() != MissileStatus::Active)
        return;

    missileData->updateGeoPosition();
    missileData->updateWeather();
    missileData->updateWindVelocity();
    missileData->updateMissileCoefficient();
    missileData->updateDthrustDirection();
    missileData->updateRelativeVelocity();
    missileData->updateNetForce();
    missileData->updateMissileState();

    simulation(missileData->getGeoPosition(), missileData->getMissile()->getID(), type);
}
