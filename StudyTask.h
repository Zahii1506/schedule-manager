#ifndef STUDYTASK_H
#define STUDYTASK_H

#include "Activity.h"
#include "IRemindable.h"

class StudyTask : public Activity, public IRemindable {
private:
    string subjectName;     // Tên môn học
    string deadline;        // Hạn chót (DD/MM/YYYY HH:MM)
    double gradeWeight;     // Trọng số điểm (%)
    int actualMinutesSpent; // Số phút học tập trung (Pomodoro)

public:
    StudyTask();
    StudyTask(string id, string title, string date, string startTime, string endTime,
              string description, bool isCompleted,
              string subjectName, string deadline, double gradeWeight, int actualMinutesSpent = 0);

    // Getters & Setters
    string getSubjectName() const;
    string getDeadline() const;
    double getGradeWeight() const;
    int getActualMinutesSpent() const;

    void setSubjectName(string subjectName);
    void setDeadline(string deadline);
    void setGradeWeight(double gradeWeight);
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

    // Override từ IRemindable
    string getReminderTime() const override;
    void triggerNotification() const override;
};

#endif 