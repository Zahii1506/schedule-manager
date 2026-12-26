#ifndef SORTBYTIMESTRATEGY_H
#define SORTBYTIMESTRATEGY_H

#include "ISortStrategy.h"

class SortByTimeStrategy : public ISortStrategy {
public:
    void sort(vector<Activity*>& activities) const override;
};

#endif // SORTBYTIMESTRATEGY_H