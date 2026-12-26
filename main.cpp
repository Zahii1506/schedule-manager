#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include "ScheduleManager.h"
#include "ScheduleConflictException.h"
#include "SortByTimeStrategy.h"
#include "SortByPriorityStrategy.h"
#include "PomodoroTimer.h"
#include "FileStorageHandler.h"
#include "IRemindable.h"
#include "StudyTask.h"
#include "WorkTask.h"
#include "Habit.h"
#include "Event.h"

using namespace std;

namespace {

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readChoice(const string& prompt, int minVal, int maxVal) {
    int val = 0;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            clearInput();
            return val;
        }
        cout << "[Loi] Vui long nhap so trong khoang [" << minVal << ", " << maxVal << "].\n";
        clearInput();
    }
}

string readLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

void seedSampleData(ScheduleManager* manager) {
    vector<Activity*> samples = {
        new Event("EV01", "Hop chuyen mon", "26/12/2026", "08:00", "09:30",
                  "Tong ket tuan", false, "Phong hop A", true),
        new StudyTask("ST01", "On tap Vat ly hat nhan", "26/12/2026", "10:00", "11:30",
                      "Giai bai tap chuong moi", false, "Vat ly hat nhan", "28/12/2026 23:59", 30.0, 0),
        new WorkTask("WT01", "Cap nhat tai lieu du an", "26/12/2026", "14:00", "15:30",
                     "Ra soat bao cao", false, "ScheduleApp", true, 0),
        new Habit("HB01", "Doc sach 30 phut", "26/12/2026", "20:00", "20:30",
                  "Duy tri thoi quen", false, {"Mon", "Wed", "Fri", "Sat"}, 5)
    };

    for (Activity* act : samples) {
        try {
            manager->addActivity(act);
        } catch (const ScheduleConflictException& ex) {
            cout << "[Bo qua mau] " << ex.what() << "\n";
            delete act;
        }
    }
    cout << "[Mau] Da nap du lieu mau.\n";
}

void addActivityInteractive(ScheduleManager* manager) {
    cout << "1. StudyTask | 2. WorkTask | 3. Habit | 4. Event\n";
    int type = readChoice("Chon loai hoat dong (1-4): ", 1, 4);

    Activity* act = nullptr;
    switch (type) {
        case 1: act = new StudyTask(); break;
        case 2: act = new WorkTask(); break;
        case 3: act = new Habit(); break;
        case 4: act = new Event(); break;
        default: return;
    }

    act->input();
    try {
        manager->addActivity(act);
        cout << "[OK] Da them hoat dong: " << act->getTitle() << "\n";
    } catch (const ScheduleConflictException& ex) {
        cout << "[Xung dot] " << ex.what() << "\n";
        delete act;
    }
}

void printSortedSchedule(ScheduleManager* manager, bool byPriority) {
    if (byPriority) {
        manager->setSortStrategy(new SortByPriorityStrategy());
        cout << "\n--- DANH SACH (UU TIEN GIAM DAN) ---\n";
    } else {
        manager->setSortStrategy(new SortByTimeStrategy());
        cout << "\n--- DANH SACH (THEO THOI GIAN) ---\n";
    }

    const vector<Activity*> list = manager->getSortedSchedule();
    if (list.empty()) {
        cout << "(Danh sach trong)\n";
        return;
    }
    for (const Activity* act : list) {
        act->display();
        cout << "----------------------------------------\n";
    }
}

void printNotifications(ScheduleManager* manager) {
    cout << "\n--- NHAC NHO (IRemindable) ---\n";
    bool any = false;
    for (Activity* act : manager->getAllActivities()) {
        if (auto* r = dynamic_cast<IRemindable*>(act)) {
            r->triggerNotification();
            any = true;
        }
    }
    if (!any) cout << "(Khong co hoat dong nao ho tro nhac nho)\n";
}

void runPomodoro(ScheduleManager* manager, PomodoroTimer& timer) {
    string id = readLine("Nhap ID StudyTask / WorkTask: ");
    Activity* act = manager->findById(id);
    if (!act) {
        cout << "[Loi] Khong tim thay ID.\n";
        return;
    }
    if (!dynamic_cast<StudyTask*>(act) && !dynamic_cast<WorkTask*>(act)) {
        cout << "[Loi] Chi ho tro StudyTask hoac WorkTask.\n";
        return;
    }
    timer.startSession(act);
    cout << "Nhan Enter de ket thuc phien (" << timer.getWorkDuration() << " phut)...";
    cin.get();
    timer.completeSession();
}

void loadFromFileToManager(ScheduleManager* manager, const string& filePath) {
    vector<Activity*> loaded = FileStorageHandler::loadFromFile(filePath);
    if (loaded.empty()) {
        cout << "[File] Khong co du lieu de nap tu " << filePath << "\n";
        return;
    }

    manager->clearAll();
    int count = 0;
    for (Activity* act : loaded) {
        try {
            manager->addActivity(act);
            ++count;
        } catch (const ScheduleConflictException& ex) {
            cout << "[Bo qua] " << ex.what() << "\n";
            delete act;
        }
    }
    cout << "[File] Da nap " << count << " hoat dong tu " << filePath << "\n";
}

void printMenu(const string& dataFile) {
    cout << "\n================ QUAN LY THOI GIAN BIEU ================\n"
         << "1. Them hoat dong\n"
         << "2. Xoa hoat dong theo ID\n"
         << "3. Xem lich (Theo thoi gian)\n"
         << "4. Xem lich (Theo do uu tien)\n"
         << "5. Xem Ma tran Eisenhower\n"
         << "6. Kich hoat nhac nho\n"
         << "7. Chay Pomodoro cho Task\n"
         << "8. Danh dau Habit hoan thanh hom nay\n"
         << "9. Luu file (" << dataFile << ")\n"
         << "10. Tai file (" << dataFile << ")\n"
         << "11. Nap du lieu mau\n"
         << "0. Thoat\n";
}

} // namespace

int main(int argc, char* argv[]) {
    ScheduleManager* manager = ScheduleManager::getInstance();
    PomodoroTimer timer(25, 5);
    const string dataFile = "schedule_data.txt";

    if (argc > 1 && string(argv[1]) == "--demo") {
        seedSampleData(manager);
        printNotifications(manager);
        printSortedSchedule(manager, true);
        manager->displayEisenhowerMatrix();
        FileStorageHandler::saveToFile(manager->getAllActivities(), dataFile);
        ScheduleManager::destroyInstance();
        return 0;
    }

    while (true) {
        printMenu(dataFile);
        int choice = readChoice("Chon: ", 0, 11);
        if (choice == 0) break;

        switch (choice) {
            case 1: addActivityInteractive(manager); break;
            case 2: {
                string id = readLine("Nhap ID can xoa: ");
                cout << (manager->removeActivity(id) ? "[OK] Da xoa.\n" : "[Loi] Khong tim thay.\n");
                break;
            }
            case 3: printSortedSchedule(manager, false); break;
            case 4: printSortedSchedule(manager, true); break;
            case 5: manager->displayEisenhowerMatrix(); break;
            case 6: printNotifications(manager); break;
            case 7: runPomodoro(manager, timer); break;
            case 8: {
                string id = readLine("Nhap ID Habit: ");
                auto* habit = dynamic_cast<Habit*>(manager->findById(id));
                if (!habit) {
                    cout << "[Loi] Khong tim thay Habit.\n";
                } else {
                    habit->markCompletedToday();
                    cout << "[OK] Streak hien tai: " << habit->getCurrentStreak() << " ngay.\n";
                }
                break;
            }
            case 9:
                cout << (FileStorageHandler::saveToFile(manager->getAllActivities(), dataFile)
                             ? "[File] Luu thanh cong.\n"
                             : "[File] Luu that bai.\n");
                break;
            case 10: loadFromFileToManager(manager, dataFile); break;
            case 11: seedSampleData(manager); break;
            default: break;
        }
    }

    ScheduleManager::destroyInstance();
    return 0;
}