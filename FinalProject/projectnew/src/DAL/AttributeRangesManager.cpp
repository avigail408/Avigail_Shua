#include "AttributeRangesManager.h"
#include <stdexcept>

AttributeRangesManager::AttributeRangesManager() = default;

const std::vector<AttributeRanges> &AttributeRangesManager::getAllRanges() const
{
    return attributeRangesArray;
}

const AttributeRanges &AttributeRangesManager::getRangesById(int id) const
{
    if (id < 0 || static_cast<size_t>(id) >= attributeRangesArray.size())
        throw std::out_of_range("ID not found in attribute ranges");
    return attributeRangesArray[id];
}

size_t AttributeRangesManager::getNumTypes() const
{
    return attributeRangesArray.size();
}

void AttributeRangesManager::setRangesArray(const std::vector<AttributeRanges>& arr)
{
    attributeRangesArray = arr;
}
