#include "Habit.h"
#include "TimeUtils.h"
#include <sstream>
#include <algorithm>

Habit::Habit() : Activity() {
    currentStreak = 0;
}

Habit::Habit(string id, string title, string date, string startTime, string endTime,
             string description, bool isCompleted,
             vector<string> repeatDays, int currentStreak)
    : Activity(id, title, date, startTime, endTime, description, isCompleted) {
    this->repeatDays = repeatDays;
    this->currentStreak = currentStreak;
}

vector<string> Habit::getRepeatDays() const { return repeatDays; }
int Habit::getCurrentStreak() const { return currentStreak; }
void Habit::setRepeatDays(const vector<string>& days) { this->repeatDays = days; }
void Habit::setCurrentStreak(int streak) { this->currentStreak = streak; }

void Habit::markCompletedToday() {
    currentStreak++;
    setIsCompleted(true);
}

int Habit::getDuration() const {
    return TimeUtils::getDuration(this);
}

bool Habit::isOverlapping(const Activity& other) const {
    return TimeUtils::isOverlapping(this, &other);
}

double Habit::calculatePriorityScore() const {
    double score = 35.0 + min(currentStreak * 5.0, 50.0);
    if (!isCompleted) score += 10.0;
    return min(score, 100.0);
}

string Habit::getDetails() const {
    string daysStr = "";
    for (size_t i = 0; i < repeatDays.size(); ++i) {
        daysStr += repeatDays[i] + (i + 1 < repeatDays.size() ? ", " : "");
    }

    ostringstream oss;
    oss << "[" << getType() << "] " << id << " - " << title << "\n"
        << "   Thoi gian: " << date << " | " << startTime << " - " << endTime
        << " | Lap lai: [" << daysStr << "]\n"
        << "   Chuoi duy tri (Streak): " << currentStreak << " ngay\n"
        << "   Trang thai: " << (isCompleted ? "Da hoan thanh" : "Chua hoan thanh")
        << " | Diem uu tien: " << calculatePriorityScore();
    if (!description.empty()) {
        oss << "\n   Ghi chu: " << description;
    }
    return oss.str();
}

void Habit::input() {
    Activity::input();
    cout << "Nhap cac thu lap lai cach nhau boi dau phay (VD: Mon,Wed,Fri): ";
    string line;
    getline(cin, line);

    repeatDays.clear();
    stringstream ss(line);
    string item;
    while (getline(ss, item, ',')) {
        if (!item.empty()) repeatDays.push_back(item);
    }

    cout << "Nhap chuoi streak hien tai (ngay): ";
    cin >> currentStreak;
    cin.ignore();
}

void Habit::display() const {
    cout << getDetails() << endl;
}

string Habit::getType() const {
    return "Habit";
}

string Habit::toFileString() const {
    string daysJoined = "";
    for (size_t i = 0; i < repeatDays.size(); ++i) {
        daysJoined += repeatDays[i] + (i + 1 < repeatDays.size() ? "," : "");
    }
    return Activity::toFileString() + "|" + daysJoined + "|" + to_string(currentStreak);
}