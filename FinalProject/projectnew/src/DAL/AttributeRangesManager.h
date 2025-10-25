#pragma once
#include <string>
#include <vector>
#include <utility>

using AttributeRanges = std::vector<std::pair<double, double>>;

class AttributeRangesManager
{
private:
    std::vector<AttributeRanges> attributeRangesArray;

public:
    AttributeRangesManager() ;
    const std::vector<AttributeRanges> &getAllRanges() const;
    const AttributeRanges &getRangesById(int id) const;
    size_t getNumTypes() const;
    void setRangesArray(const std::vector<AttributeRanges>& arr);
};