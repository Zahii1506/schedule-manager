#ifndef EVENT_H
#define EVENT_H

#include "Activity.h"
#include "IRemindable.h"

class Event : public Activity, public IRemindable {
private:
    string location;    // Địa điểm tổ chức
    bool isMandatory;   // Sự kiện bắt buộc hay không

public:
    Event();
    Event(string id, string title, string date, string startTime, string endTime,
          string description, bool isCompleted,
          string location, bool isMandatory);

    // Getters & Setters
    string getLocation() const;
    bool getIsMandatory() const;
    void setLocation(string location);
    void setIsMandatory(bool mandatory);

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