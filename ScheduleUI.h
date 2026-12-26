#ifndef SCHEDULEUI_H
#define SCHEDULEUI_H

#include "ScheduleManager.h"
#include "PomodoroTimer.h"
#include <string>

class ScheduleUI {
private:
    ScheduleManager* manager;
    PomodoroTimer timer;
    std::string dataFile;

    void clearInputBuffer() const;
    int readInt(const std::string& prompt, int minVal, int maxVal) const;
    std::string readLine(const std::string& prompt) const;

    void showMainMenu() const;
    void handleAddActivity();
    void handleRemoveActivity();
    void handleViewSchedule(bool byPriority);
    void handleEisenhowerMatrix() const;
    void handleNotifications() const;
    void handlePomodoro();
    void handleCompleteHabit();
    void handleSaveFile() const;
    void handleLoadFile();

public:
    ScheduleUI(const std::string& filePath = "schedule_data.txt");
    void run();
};

#endif