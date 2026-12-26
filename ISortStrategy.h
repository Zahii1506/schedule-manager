#ifndef ISORTSTRATEGY_H
#define ISORTSTRATEGY_H

#include <vector>
#include "Activity.h"

using namespace std;

class ISortStrategy {
public:
    virtual ~ISortStrategy() {}
    virtual void sort(vector<Activity*>& activities) const = 0;
};

#endif 