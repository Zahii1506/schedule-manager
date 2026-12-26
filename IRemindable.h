#ifndef IREMINDABLE_H
#define IREMINDABLE_H

#include <string>

using namespace std;

class IRemindable {
public:
    virtual ~IRemindable() {}
    virtual string getReminderTime() const = 0;
    virtual void triggerNotification() const = 0;
};

#endif 