#include "SortByTimeStrategy.h"
#include "TimeUtils.h"
#include <algorithm>

void SortByTimeStrategy::sort(vector<Activity*>& activities) const {
    std::sort(activities.begin(), activities.end(), [](const Activity* a, const Activity* b) {
        long long tA = TimeUtils::toAbsoluteMinutes(a->getDate(), a->getStartTime());
        long long tB = TimeUtils::toAbsoluteMinutes(b->getDate(), b->getStartTime());
        return tA < tB;
    });
}