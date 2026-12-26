#include "SortByPriorityStrategy.h"
#include "StudyTask.h"
#include "WorkTask.h"
#include "Habit.h"
#include "Event.h"
#include <algorithm>

double SortByPriorityStrategy::getPriorityScore(const Activity* act) {
    if (!act) return 0.0;
    if (const StudyTask* st = dynamic_cast<const StudyTask*>(act)) return st->calculatePriorityScore();
    if (const WorkTask* wt = dynamic_cast<const WorkTask*>(act)) return wt->calculatePriorityScore();
    if (const Habit* hb = dynamic_cast<const Habit*>(act)) return hb->calculatePriorityScore();
    if (const Event* ev = dynamic_cast<const Event*>(act)) return ev->calculatePriorityScore();
    return 0.0;
}

void SortByPriorityStrategy::sort(vector<Activity*>& activities) const {
    std::sort(activities.begin(), activities.end(), [](const Activity* a, const Activity* b) {
        return getPriorityScore(a) > getPriorityScore(b);
    });
}