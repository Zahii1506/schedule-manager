#ifndef POMODOROTIMER_H
#define POMODOROTIMER_H

#include "Activity.h"

class PomodoroTimer {
private:
    int workDuration;       // Mặc định 25 phút
    int breakDuration;      // Mặc định 5 phút
    bool isRunning;
    Activity* currentTask;  // Trỏ tới WorkTask hoặc StudyTask

public:
    PomodoroTimer(int workDuration = 25, int breakDuration = 5);

    void setDurations(int workMin, int breakMin);
    int getWorkDuration() const;
    int getBreakDuration() const;

    void startSession(Activity* task);
    void pause();
    void completeSession();
};

#endif 