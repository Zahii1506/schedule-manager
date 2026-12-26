#include "StudyTask.h"
#include "TimeUtils.h"
#include <sstream>
#include <algorithm>

StudyTask::StudyTask() : Activity() {
    subjectName = "";
    deadline = "";
    gradeWeight = 0.0;
    actualMinutesSpent = 0;
}

StudyTask::StudyTask(string id, string title, string date, string startTime, string endTime,
                     string description, bool isCompleted,
                     string subjectName, string deadline, double gradeWeight, int actualMinutesSpent)
    : Activity(id, title, date, startTime, endTime, description, isCompleted) {
    this->subjectName = subjectName;
    this->deadline = deadline;
    this->gradeWeight = gradeWeight;
    this->actualMinutesSpent = actualMinutesSpent;
}

string StudyTask::getSubjectName() const { return subjectName; }
string StudyTask::getDeadline() const { return deadline; }
double StudyTask::getGradeWeight() const { return gradeWeight; }
int StudyTask::getActualMinutesSpent() const { return actualMinutesSpent; }

void StudyTask::setSubjectName(string subjectName) { this->subjectName = subjectName; }
void StudyTask::setDeadline(string deadline) { this->deadline = deadline; }
void StudyTask::setGradeWeight(double gradeWeight) { this->gradeWeight = gradeWeight; }
void StudyTask::logFocusTime(int minutes) { if (minutes > 0) actualMinutesSpent += minutes; }

int StudyTask::getDuration() const {
    return TimeUtils::getDuration(this);
}

bool StudyTask::isOverlapping(const Activity& other) const {
    return TimeUtils::isOverlapping(this, &other);
}

double StudyTask::calculatePriorityScore() const {
    double normalizedWeight = (gradeWeight <= 1.0) ? (gradeWeight * 100.0) : gradeWeight;
    double weightScore = min(normalizedWeight * 0.6, 60.0);

    string dlDate = (deadline.size() >= 10) ? deadline.substr(0, 10) : date;
    string dlTime = (deadline.size() >= 16) ? deadline.substr(11, 5) : "23:59";
    long long startAbs = TimeUtils::toAbsoluteMinutes(date, startTime);
    long long dlAbs = TimeUtils::toAbsoluteMinutes(dlDate, dlTime);
    long long hoursLeft = (dlAbs - startAbs) / 60;

    double urgencyScore = 10.0;
    if (hoursLeft <= 24) urgencyScore = 40.0;
    else if (hoursLeft <= 72) urgencyScore = 30.0;
    else if (hoursLeft <= 168) urgencyScore = 20.0;

    return min(weightScore + urgencyScore, 100.0);
}

string StudyTask::getDetails() const {
    ostringstream oss;
    oss << "[" << getType() << "] " << id << " - " << title << " (Mon: " << subjectName << ")\n"
        << "   Thoi gian: " << date << " | " << startTime << " - " << endTime
        << " (" << getDuration() << " phut)\n"
        << "   Deadline: " << deadline << " | Trong so: " << gradeWeight << "% | Da hoc: " << actualMinutesSpent << " phut\n"
        << "   Trang thai: " << (isCompleted ? "Da hoan thanh" : "Chua hoan thanh")
        << " | Diem uu tien: " << calculatePriorityScore();
    if (!description.empty()) {
        oss << "\n   Ghi chu: " << description;
    }
    return oss.str();
}

void StudyTask::input() {
    Activity::input();
    cout << "Nhap ten mon hoc: ";
    getline(cin, subjectName);

    cout << "Nhap han chot/deadline (DD/MM/YYYY HH:MM): ";
    getline(cin, deadline);

    cout << "Nhap trong so diem (%): ";
    cin >> gradeWeight;
    cin.ignore();
    actualMinutesSpent = 0;
}

void StudyTask::display() const {
    cout << getDetails() << endl;
}

string StudyTask::getType() const {
    return "StudyTask";
}

string StudyTask::toFileString() const {
    return Activity::toFileString() + "|" + subjectName + "|" + deadline + "|" +
           to_string(gradeWeight) + "|" + to_string(actualMinutesSpent);
}

string StudyTask::getReminderTime() const {
    int totalMin = TimeUtils::parseTimeToMinutes(startTime) - 30;
    return date + " " + TimeUtils::formatMinutesToTime(totalMin);
}

void StudyTask::triggerNotification() const {
    cout << "[NHAC NHO HOC TAP] Luc " << getReminderTime()
         << " -> Sap den gio hoc mon " << subjectName << ": " << title
         << " (Deadline: " << deadline << ")" << endl;
}