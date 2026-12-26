#ifndef HABIT_H
#define HABIT_H

#include "Activity.h"
#include <vector>

class Habit : public Activity {
private:
    vector<string> repeatDays;  // Các thứ lặp lại trong tuần (VD: Mon, Wed, Fri)
    int currentStreak;          // Chuỗi ngày duy trì liên tiếp

public:
    Habit();
    Habit(string id, string title, string date, string startTime, string endTime,
          string description, bool isCompleted,
          vector<string> repeatDays, int currentStreak = 0);

    // Getters & Setters
    vector<string> getRepeatDays() const;
    int getCurrentStreak() const;
    void setRepeatDays(const vector<string>& days);
    void setCurrentStreak(int streak);

    // Nghiệp vụ
    void markCompletedToday();
    int getDuration() const;
    bool isOverlapping(const Activity& other) const;
    double calculatePriorityScore() const;
    string getDetails() const;

    // Override từ Activity
    void input() override;
    void display() const override;
    string getType() const override;
    string toFileString() const override;
};

#endif 