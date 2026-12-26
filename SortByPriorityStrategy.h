#ifndef SORTBYPRIORITYSTRATEGY_H
#define SORTBYPRIORITYSTRATEGY_H

#include "ISortStrategy.h"

class SortByPriorityStrategy : public ISortStrategy {
public:
    void sort(vector<Activity*>& activities) const override;
    static double getPriorityScore(const Activity* act);
};

#endif 