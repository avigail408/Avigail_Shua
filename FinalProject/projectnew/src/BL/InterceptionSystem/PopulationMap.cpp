#include "PopulationMap.h"
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

PopulationMap::PopulationMap(double lat_origin, double lon_origin, int rows, int cols, double resolution)
    : origin_lat(lat_origin), origin_lon(lon_origin), resolution(resolution), rows(rows), cols(cols),
      matrix(rows, std::vector<bool>(cols, false)) {}

bool PopulationMap::coordToIndex(double lat, double lon, int& i, int& j) const {
    i = static_cast<int>((lat - origin_lat) / resolution);
    j = static_cast<int>((lon - origin_lon) / resolution);
    return (i >= 0 && i < rows && j >= 0 && j < cols);
}

bool PopulationMap::isPopulated(double lat, double lon) const {
    int i, j;
    if (coordToIndex(lat, lon, i, j)) {
        return matrix[i][j];
    }
    return false;
}

bool PopulationMap::setPopulation(double lat, double lon, bool populated) {
    int i, j;
    if (coordToIndex(lat, lon, i, j)) {
        matrix[i][j] = populated;
        return true;
    }
    return false;
}

bool PopulationMap::getCell(int i, int j) const {
    if (i >= 0 && i < rows && j >= 0 && j < cols) {
        return matrix[i][j];
    }
    return false;
}

bool PopulationMap::setCell(int i, int j, bool populated) {
    if (i >= 0 && i < rows && j >= 0 && j < cols) {
        matrix[i][j] = populated;
        return true;
    }
    return false;
}
bool PopulationMap::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Failed to open " << filename << "\n";
        return false;
    }

    try {
        json j;
        file >> j;  

        for (const auto& obj : j) {
            double lat = obj["latitude"];
            double lon = obj["longitude"];
            bool populated = obj["populated"];
            setPopulation(lat, lon, populated);
        }
    } catch (const json::parse_error& e) {
        std::cerr << "JSON parse error: " << e.what() << "\n";
        return false;
    }

    return true;
}
