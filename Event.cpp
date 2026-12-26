#include "Event.h"
#include "TimeUtils.h"
#include <sstream>

Event::Event() : Activity() {
    location = "";
    isMandatory = false;
}

Event::Event(string id, string title, string date, string startTime, string endTime,
             string description, bool isCompleted,
             string location, bool isMandatory)
    : Activity(id, title, date, startTime, endTime, description, isCompleted) {
    this->location = location;
    this->isMandatory = isMandatory;
}

string Event::getLocation() const { return location; }
bool Event::getIsMandatory() const { return isMandatory; }
void Event::setLocation(string location) { this->location = location; }
void Event::setIsMandatory(bool mandatory) { this->isMandatory = mandatory; }

int Event::getDuration() const {
    return TimeUtils::getDuration(this);
}

bool Event::isOverlapping(const Activity& other) const {
    return TimeUtils::isOverlapping(this, &other);
}

double Event::calculatePriorityScore() const {
    return isMandatory ? 100.0 : 55.0;
}

string Event::getDetails() const {
    ostringstream oss;
    oss << "[" << getType() << "] " << id << " - " << title << " (Dia diem: " << location << ")\n"
        << "   Thoi gian: " << date << " | " << startTime << " - " << endTime
        << " | Bat buoc: " << (isMandatory ? "Co (Co dinh)" : "Khong") << "\n"
        << "   Trang thai: " << (isCompleted ? "Da hoan thanh" : "Chua hoan thanh")
        << " | Diem uu tien: " << calculatePriorityScore();
    if (!description.empty()) {
        oss << "\n   Ghi chu: " << description;
    }
    return oss.str();
}

void Event::input() {
    Activity::input();
    cout << "Nhap dia diem su kien: ";
    getline(cin, location);

    int mandatoryFlag = 0;
    cout << "Su kien co bat buoc tham gia khong? (1: Co, 0: Khong): ";
    cin >> mandatoryFlag;
    cin.ignore();
    isMandatory = (mandatoryFlag == 1);
}

void Event::display() const {
    cout << getDetails() << endl;
}

string Event::getType() const {
    return "Event";
}

string Event::toFileString() const {
    return Activity::toFileString() + "|" + location + "|" + (isMandatory ? "1" : "0");
}

string Event::getReminderTime() const {
    int totalMin = TimeUtils::parseTimeToMinutes(startTime) - 15;
    return date + " " + TimeUtils::formatMinutesToTime(totalMin);
}

void Event::triggerNotification() const {
    cout << "[NHAC NHO SU KIEN] Luc " << getReminderTime()
         << " -> Su kien \"" << title << "\" tai " << location
         << (isMandatory ? " [BAT BUOC]" : "") << endl;
}