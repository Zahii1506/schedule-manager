#include "WorkTask.h"
#include "TimeUtils.h"
#include <sstream>
#include <algorithm>

WorkTask::WorkTask() : Activity() {
    projectName = "";
    isUrgent = false;
    actualMinutesSpent = 0;
}

WorkTask::WorkTask(string id, string title, string date, string startTime, string endTime,
                   string description, bool isCompleted,
                   string projectName, bool isUrgent, int actualMinutesSpent)
    : Activity(id, title, date, startTime, endTime, description, isCompleted) {
    this->projectName = projectName;
    this->isUrgent = isUrgent;
    this->actualMinutesSpent = actualMinutesSpent;
}

string WorkTask::getProjectName() const { return projectName; }
bool WorkTask::getIsUrgent() const { return isUrgent; }
int WorkTask::getActualMinutesSpent() const { return actualMinutesSpent; }

void WorkTask::setProjectName(string projectName) { this->projectName = projectName; }
void WorkTask::setIsUrgent(bool urgent) { this->isUrgent = urgent; }

void WorkTask::logFocusTime(int minutes) {
    if (minutes > 0) actualMinutesSpent += minutes;
}

int WorkTask::getDuration() const {
    return TimeUtils::getDuration(this);
}

bool WorkTask::isOverlapping(const Activity& other) const {
    return TimeUtils::isOverlapping(this, &other);
}

double WorkTask::calculatePriorityScore() const {
    double score = 40.0;
    if (isUrgent) score += 45.0;
    if (actualMinutesSpent == 0) score += 10.0;
    return min(score, 100.0);
}

string WorkTask::getDetails() const {
    ostringstream oss;
    oss << "[" << getType() << "] " << id << " - " << title << " (Du an: " << projectName << ")\n"
        << "   Thoi gian: " << date << " | " << startTime << " - " << endTime
        << " (" << getDuration() << " phut)\n"
        << "   Khan cap: " << (isUrgent ? "Co" : "Khong")
        << " | Pomodoro tich luy: " << actualMinutesSpent << " phut\n"
        << "   Trang thai: " << (isCompleted ? "Da hoan thanh" : "Chua hoan thanh")
        << " | Diem uu tien: " << calculatePriorityScore();
    if (!description.empty()) {
        oss << "\n   Ghi chu: " << description;
    }
    return oss.str();
}

void WorkTask::input() {
    Activity::input();
    cout << "Nhap ten du an: ";
    getline(cin, projectName);

    int urgentFlag = 0;
    cout << "Cong viec co khan cap khong? (1: Co, 0: Khong): ";
    cin >> urgentFlag;
    cin.ignore();
    isUrgent = (urgentFlag == 1);
    actualMinutesSpent = 0;
}

void WorkTask::display() const {
    cout << getDetails() << endl;
}

string WorkTask::getType() const {
    return "WorkTask";
}

string WorkTask::toFileString() const {
    return Activity::toFileString() + "|" + projectName + "|" +
           (isUrgent ? "1" : "0") + "|" + to_string(actualMinutesSpent);
}