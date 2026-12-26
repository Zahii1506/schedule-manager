#include "ScheduleManager.h"
#include "TimeUtils.h"
#include "Event.h"
#include <iostream>

ScheduleManager* ScheduleManager::instance = nullptr;

ScheduleManager::ScheduleManager() {
    sortStrategy = new SortByTimeStrategy();
}

ScheduleManager::~ScheduleManager() {
    clearAll();
    delete sortStrategy;
    sortStrategy = nullptr;
}

ScheduleManager* ScheduleManager::getInstance() {
    if (instance == nullptr) {
        instance = new ScheduleManager();
    }
    return instance;
}

void ScheduleManager::destroyInstance() {
    delete instance;
    instance = nullptr;
}

void ScheduleManager::setSortStrategy(ISortStrategy* strategy) {
    if (strategy != nullptr) {
        delete sortStrategy;
        sortStrategy = strategy;
    }
}

vector<Activity*> ScheduleManager::findConflicts(const Activity* newAct) const {
    vector<Activity*> conflicts;
    for (Activity* act : activityList) {
        if (TimeUtils::isOverlapping(act, newAct)) {
            conflicts.push_back(act);
        }
    }
    return conflicts;
}

void ScheduleManager::addActivity(Activity* a) {
    if (!a) return;

    vector<Activity*> conflicts = findConflicts(a);
    Event* newEvent = dynamic_cast<Event*>(a);

    for (Activity* conflictAct : conflicts) {
        Event* existingEvent = dynamic_cast<Event*>(conflictAct);
        if ((existingEvent && existingEvent->getIsMandatory()) ||
            (newEvent && newEvent->getIsMandatory())) {
            throw ScheduleConflictException(
                "Xung dot lich trinh! Hoat dong \"" + a->getTitle() +
                "\" (" + a->getStartTime() + "-" + a->getEndTime() +
                ") bi trung khung gio voi su kien bat buoc \"" +
                conflictAct->getTitle() + "\" (" + conflictAct->getStartTime() +
                "-" + conflictAct->getEndTime() + ")."
            );
        }
    }

    if (!conflicts.empty()) {
        cout << "[Canh bao] Hoat dong \"" << a->getTitle()
             << "\" trung gio voi " << conflicts.size()
             << " hoat dong khong bat buoc khac." << endl;
    }

    activityList.push_back(a);
}

bool ScheduleManager::removeActivity(const string& id) {
    for (size_t i = 0; i < activityList.size(); ++i) {
        if (activityList[i]->getId() == id) {
            delete activityList[i];
            activityList.erase(activityList.begin() + i);
            return true;
        }
    }
    return false;
}

Activity* ScheduleManager::findById(const string& id) const {
    for (Activity* act : activityList) {
        if (act->getId() == id) return act;
    }
    return nullptr;
}

vector<vector<Activity*>> ScheduleManager::getEisenhowerMatrix() const {
    vector<vector<Activity*>> matrix(4);
    for (Activity* act : activityList) {
        double score = SortByPriorityStrategy::getPriorityScore(act);
        if (score >= 80.0) {
            matrix[0].push_back(act); // Q1: Quan trọng & Khẩn cấp
        } else if (score >= 55.0) {
            matrix[1].push_back(act); // Q2: Quan trọng & Không khẩn cấp
        } else if (score >= 40.0) {
            matrix[2].push_back(act); // Q3: Không quan trọng & Khẩn cấp
        } else {
            matrix[3].push_back(act); // Q4: Không quan trọng & Không khẩn cấp
        }
    }
    return matrix;
}

void ScheduleManager::displayEisenhowerMatrix() const {
    vector<vector<Activity*>> matrix = getEisenhowerMatrix();
    const string titles[4] = {
        "GOC I   - QUAN TRONG & KHAN CAP (Lam ngay)",
        "GOC II  - QUAN TRONG & KHONG KHAN CAP (Len lich)",
        "GOC III - KHONG QUAN TRONG & KHAN CAP (Xu ly nhanh)",
        "GOC IV  - KHONG QUAN TRONG & KHONG KHAN CAP (De sau)"
    };

    cout << "\n================ MA TRAN EISENHOWER ================\n";
    for (int i = 0; i < 4; ++i) {
        cout << titles[i] << " (" << matrix[i].size() << "):\n";
        if (matrix[i].empty()) {
            cout << "   (Trong)\n";
        } else {
            for (Activity* act : matrix[i]) {
                cout << "   - [" << act->getId() << "] " << act->getTitle()
                     << " (Diem: " << SortByPriorityStrategy::getPriorityScore(act) << ")\n";
            }
        }
    }
    cout << "====================================================\n";
}

vector<Activity*> ScheduleManager::getSortedSchedule() const {
    vector<Activity*> sortedList = activityList;
    if (sortStrategy != nullptr) {
        sortStrategy->sort(sortedList);
    }
    return sortedList;
}

const vector<Activity*>& ScheduleManager::getAllActivities() const {
    return activityList;
}

void ScheduleManager::setActivities(const vector<Activity*>& list) {
    clearAll();
    activityList = list;
}

void ScheduleManager::clearAll() {
    for (Activity* act : activityList) {
        delete act;
    }
    activityList.clear();
}