#pragma once

#include <string>
#include <vector>

class PopulationMap {
public:
    PopulationMap(double lat_origin, double lon_origin, int rows = 2000, int cols = 2000, double resolution = 0.0001);

    bool loadFromFile(const std::string& filename);
    bool isPopulated(double lat, double lon) const;
    bool setPopulation(double lat, double lon, bool populated); 

    double getOriginLat() const { return origin_lat; }
    double getOriginLon() const { return origin_lon; }
    double getResolution() const { return resolution; }
    int getRows() const { return rows; }
    int getCols() const { return cols; }

    bool getCell(int i, int j) const;
    bool setCell(int i, int j, bool populated);

private:
    double origin_lat;
    double origin_lon;
    double resolution;
    int rows;
    int cols;

    std::vector<std::vector<bool>> matrix;

    bool coordToIndex(double lat, double lon, int& i, int& j) const;
};
