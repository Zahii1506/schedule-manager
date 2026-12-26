#include "ScheduleUI.h"
#include "StudyTask.h"
#include "WorkTask.h"
#include "Habit.h"
#include "Event.h"
#include "IRemindable.h"
#include "FileStorageHandler.h"
#include "ScheduleConflictException.h"
#include "SortByTimeStrategy.h"
#include "SortByPriorityStrategy.h"
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

ScheduleUI::ScheduleUI(const string& filePath)
    : manager(ScheduleManager::getInstance()), timer(25, 5), dataFile(filePath) {}

void ScheduleUI::clearInputBuffer() const {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int ScheduleUI::readInt(const string& prompt, int minVal, int maxVal) const {
    int value = 0;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            clearInputBuffer();
            return value;
        }
        cout << "[Loi] Vui long nhap so tu " << minVal << " den " << maxVal << ".\n";
        clearInputBuffer();
    }
}

string ScheduleUI::readLine(const string& prompt) const {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

void ScheduleUI::showMainMenu() const {
    cout << "\n================ QUAN LY THOI GIAN BIEU ================\n"
         << "1. Them hoat dong / su kien moi\n"
         << "2. Xoa hoat dong / su kien theo ID\n"
         << "3. Xem lich trinh (Sap xep theo thoi gian)\n"
         << "4. Xem lich trinh (Sap xep theo do uu tien)\n"
         << "5. Xem Ma tran Eisenhower\n"
         << "6. Kich hoat nhac nho (IRemindable)\n"
         << "7. Chay phien Pomodoro cho Task\n"
         << "8. Danh dau Habit hoan thanh hom nay\n"
         << "9. Luu du lieu ra file (" << dataFile << ")\n"
         << "10. Tai du lieu tu file (" << dataFile << ")\n"
         << "0. Thoat\n"
         << "========================================================\n";
}

void ScheduleUI::handleAddActivity() {
    cout << "\n--- CHON LOAI HOAT DONG ---\n"
         << "1. StudyTask (Lich hoc / Bai tap)\n"
         << "2. WorkTask  (Cong viec / Du an)\n"
         << "3. Habit     (Thoi quen hang ngay)\n"
         << "4. Event     (Su kien co dinh)\n";
    int type = readInt("Chon loai (1-4): ", 1, 4);

    Activity* act = nullptr;
    if (type == 1) act = new StudyTask();
    else if (type == 2) act = new WorkTask();
    else if (type == 3) act = new Habit();
    else if (type == 4) act = new Event();

    act->input();

    try {
        manager->addActivity(act);
        cout << "[Thanh cong] Da them \"" << act->getTitle() << "\" vao lich trinh.\n";
    } catch (const ScheduleConflictException& ex) {
        cout << "[NGOAI LE TRUNG LICH] " << ex.what() << "\n";
        delete act;
    }
}

void ScheduleUI::handleRemoveActivity() {
    if (manager->getAllActivities().empty()) {
        cout << "[Thong bao] Lich trinh hien dang trong.\n";
        return;
    }

    string id = readLine("Nhap ID hoat dong can xoa: ");
    if (manager->removeActivity(id)) {
        cout << "[Thanh cong] Da xoa hoat dong co ID: " << id << "\n";
    } else {
        cout << "[Loi] Khong tim thay hoat dong voi ID: " << id << "\n";
    }
}

void ScheduleUI::handleViewSchedule(bool byPriority) {
    if (byPriority) {
        manager->setSortStrategy(new SortByPriorityStrategy());
        cout << "\n--- LICH TRINH (THEO DO UU TIEN GIAM DAN) ---\n";
    } else {
        manager->setSortStrategy(new SortByTimeStrategy());
        cout << "\n--- LICH TRINH (THEO THU TU THOI GIAN) ---\n";
    }

    vector<Activity*> list = manager->getSortedSchedule();
    if (list.empty()) {
        cout << "(Chua co hoat dong nao)\n";
        return;
    }

    for (const Activity* act : list) {
        act->display();
        cout << "---------------------------------------------\n";
    }
}

void ScheduleUI::handleEisenhowerMatrix() const {
    manager->displayEisenhowerMatrix();
}

void ScheduleUI::handleNotifications() const {
    cout << "\n--- NHAC NHO (IRemindable) ---\n";
    bool found = false;
    for (Activity* act : manager->getAllActivities()) {
        if (IRemindable* r = dynamic_cast<IRemindable*>(act)) {
            r->triggerNotification();
            found = true;
        }
    }
    if (!found) {
        cout << "(Khong co StudyTask hoac Event nao de nhac nho)\n";
    }
}

void ScheduleUI::handlePomodoro() {
    string id = readLine("Nhap ID StudyTask / WorkTask: ");
    Activity* act = manager->findById(id);
    if (!act) {
        cout << "[Loi] Khong tim thay hoat dong voi ID: " << id << "\n";
        return;
    }

    if (!dynamic_cast<StudyTask*>(act) && !dynamic_cast<WorkTask*>(act)) {
        cout << "[Loi] Pomodoro chi ap dung cho StudyTask hoac WorkTask.\n";
        return;
    }

    timer.startSession(act);
    cout << "Nhan Enter de hoan thanh phien Pomodoro (" << timer.getWorkDuration() << " phut)...";
    cin.get();
    timer.completeSession();
}

void ScheduleUI::handleCompleteHabit() {
    string id = readLine("Nhap ID Habit: ");
    Habit* habit = dynamic_cast<Habit*>(manager->findById(id));
    if (!habit) {
        cout << "[Loi] Khong tim thay Habit voi ID: " << id << "\n";
        return;
    }
    habit->markCompletedToday();
    cout << "[Thanh cong] Streak moi cua \"" << habit->getTitle() << "\": "
         << habit->getCurrentStreak() << " ngay.\n";
}

void ScheduleUI::handleSaveFile() const {
    if (FileStorageHandler::saveToFile(manager->getAllActivities(), dataFile)) {
        cout << "[File] Da luu " << manager->getAllActivities().size()
             << " hoat dong vao " << dataFile << "\n";
    } else {
        cout << "[File] Luu file that bai.\n";
    }
}

void ScheduleUI::handleLoadFile() {
    vector<Activity*> loaded = FileStorageHandler::loadFromFile(dataFile);
    if (loaded.empty()) {
        cout << "[File] Khong co du lieu hop le trong " << dataFile << "\n";
        return;
    }

    manager->clearAll();
    int addedCount = 0;
    for (Activity* act : loaded) {
        try {
            manager->addActivity(act);
            addedCount++;
        } catch (const ScheduleConflictException& ex) {
            cout << "[Bo qua khi tai] " << ex.what() << "\n";
            delete act;
        }
    }
    cout << "[File] Da tai thanh cong " << addedCount << " hoat dong.\n";
}

void ScheduleUI::run() {
    while (true) {
        showMainMenu();
        int choice = readInt("Chon chuc nang (0-10): ", 0, 10);

        if (choice == 0) {
            cout << "Tam biet!\n";
            break;
        }

        switch (choice) {
            case 1: handleAddActivity(); break;
            case 2: handleRemoveActivity(); break;
            case 3: handleViewSchedule(false); break;
            case 4: handleViewSchedule(true); break;
            case 5: handleEisenhowerMatrix(); break;
            case 6: handleNotifications(); break;
            case 7: handlePomodoro(); break;
            case 8: handleCompleteHabit(); break;
            case 9: handleSaveFile(); break;
            case 10: handleLoadFile(); break;
            default: break;
        }
    }
}