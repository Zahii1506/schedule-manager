#ifndef WORKTASK_H
#define WORKTASK_H

#include "Activity.h"

class WorkTask : public Activity {
private:
    string projectName;     // Tên dự án / Công việc
    bool isUrgent;          // Khẩn cấp hay không
    int actualMinutesSpent; // Số phút tập trung (Pomodoro)

public:
    WorkTask();
    WorkTask(string id, string title, string date, string startTime, string endTime,
             string description, bool isCompleted,
             string projectName, bool isUrgent, int actualMinutesSpent = 0);

    // Getters & Setters
    string getProjectName() const;
    bool getIsUrgent() const;
    int getActualMinutesSpent() const;

    void setProjectName(string projectName);
    void setIsUrgent(bool urgent);
    void logFocusTime(int minutes);

    // Nghiệp vụ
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