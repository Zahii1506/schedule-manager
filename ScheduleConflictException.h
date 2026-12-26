#ifndef SCHEDULECONFLICTEXCEPTION_H
#define SCHEDULECONFLICTEXCEPTION_H

#include <exception>
#include <string>

using namespace std;

class ScheduleConflictException : public exception {
private:
    string message;

public:
    explicit ScheduleConflictException(const string& msg) : message(msg) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif 