#ifndef SCHEDULEMANAGER_H
#define SCHEDULEMANAGER_H

#include <vector>
#include <string>
#include "Activity.h"
#include "ISortStrategy.h"
#include "SortByTimeStrategy.h"
#include "SortByPriorityStrategy.h"
#include "ScheduleConflictException.h"

using namespace std;

class ScheduleManager {
private:
    static ScheduleManager* instance;
    vector<Activity*> activityList;
    ISortStrategy* sortStrategy;

    ScheduleManager();

public:
    ScheduleManager(const ScheduleManager&) = delete;
    void operator=(const ScheduleManager&) = delete;
    ~ScheduleManager();

    static ScheduleManager* getInstance();
    static void destroyInstance();

    void setSortStrategy(ISortStrategy* strategy);
    void addActivity(Activity* a);
    bool removeActivity(const string& id);
    Activity* findById(const string& id) const;

    vector<Activity*> findConflicts(const Activity* newAct) const;
    vector<vector<Activity*>> getEisenhowerMatrix() const;
    void displayEisenhowerMatrix() const;
    vector<Activity*> getSortedSchedule() const;

    const vector<Activity*>& getAllActivities() const;
    void setActivities(const vector<Activity*>& list);
    void clearAll();
};

#endif 