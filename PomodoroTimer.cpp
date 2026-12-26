#include "PomodoroTimer.h"
#include "WorkTask.h"
#include "StudyTask.h"
#include <iostream>

PomodoroTimer::PomodoroTimer(int workDuration, int breakDuration) {
    this->workDuration = workDuration;
    this->breakDuration = breakDuration;
    this->isRunning = false;
    this->currentTask = nullptr;
}

void PomodoroTimer::setDurations(int workMin, int breakMin) {
    if (workMin > 0) workDuration = workMin;
    if (breakMin > 0) breakDuration = breakMin;
}

int PomodoroTimer::getWorkDuration() const { return workDuration; }
int PomodoroTimer::getBreakDuration() const { return breakDuration; }

void PomodoroTimer::startSession(Activity* task) {
    if (!task) {
        cout << "[Pomodoro] Khong co nhiem vu hop le!" << endl;
        return;
    }
    currentTask = task;
    isRunning = true;
    cout << "[Pomodoro] Bat dau phien tap trung " << workDuration
         << " phut cho: \"" << currentTask->getTitle() << "\"" << endl;
}

void PomodoroTimer::pause() {
    if (!isRunning) {
        cout << "[Pomodoro] Bo dem hien dang tam dung." << endl;
        return;
    }
    isRunning = false;
    cout << "[Pomodoro] Da tam dung phien tap trung cho: \""
         << (currentTask ? currentTask->getTitle() : "N/A") << "\"" << endl;
}

void PomodoroTimer::completeSession() {
    if (currentTask == nullptr) {
        cout << "[Pomodoro] Chua co phien lam viec nao duoc khoi chay!" << endl;
        return;
    }

    isRunning = false;

    if (WorkTask* wt = dynamic_cast<WorkTask*>(currentTask)) {
        wt->logFocusTime(workDuration);
    } else if (StudyTask* st = dynamic_cast<StudyTask*>(currentTask)) {
        st->logFocusTime(workDuration);
    }

    cout << "[Pomodoro] Hoan thanh phien! Da cong " << workDuration
         << " phut vao \"" << currentTask->getTitle()
         << "\". Nghi giai lao " << breakDuration << " phut!" << endl;

    currentTask = nullptr;
}