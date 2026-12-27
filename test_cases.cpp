#include <iostream>
#include <fstream>
#include <cmath>
#include "ScheduleManager.h"
#include "StudyTask.h"
#include "WorkTask.h"
#include "Habit.h"
#include "Event.h"
#include "PomodoroTimer.h"
#include "FileStorageHandler.h"
#include "TimeUtils.h"

using namespace std;

void printResult(const string& tc, bool passed, const string& note = "") {
    cout << "[" << (passed ? "PASS" : "FAIL/BUG") << "] " << tc;
    if (!note.empty()) cout << " -> " << note;
    cout << endl;
}

int main() {
    ScheduleManager* mgr = ScheduleManager::getInstance();

    // TC01 - TC03: Them hop le & bat trung lich ca hai chieu
    Event* ev1 = new Event("EV01", "Thi OOP", "15/12/2026", "08:00", "10:00", "", false, "C32", true);
    StudyTask* st1 = new StudyTask("ST01", "Do an", "15/12/2026", "10:30", "12:30", "", false, "OOP", "16/12/2026 23:59", 30.0);
    WorkTask* wt1 = new WorkTask("WT01", "Soan bai", "15/12/2026", "14:00", "16:00", "", false, "The TutorX", true, 0);
    Habit* hb1 = new Habit("HB01", "Chay bo", "15/12/2026", "17:00", "17:45", "", false, {"Mon", "Wed"}, 8);
    mgr->addActivity(ev1); mgr->addActivity(st1); mgr->addActivity(wt1); mgr->addActivity(hb1);
    printResult("TC01 Them 4 hoat dong hop le", mgr->getAllActivities().size() == 4);

    WorkTask* wtConflict = new WorkTask("WT02", "Hop", "15/12/2026", "09:00", "10:30", "", false, "Phu", false);
    bool caught1 = false;
    try { mgr->addActivity(wtConflict); }
    catch (const ScheduleConflictException&) { caught1 = true; delete wtConflict; }
    printResult("TC02 Trung gio Event bat buoc (cu)", caught1 && mgr->getAllActivities().size() == 4);

    Event* evConflict = new Event("EV02", "Hop bat buoc", "15/12/2026", "14:30", "15:00", "", false, "P1", true);
    bool caught2 = false;
    try { mgr->addActivity(evConflict); }
    catch (const ScheduleConflictException&) { caught2 = true; delete evConflict; }
    printResult("TC03 Event bat buoc moi trung gio WT01", caught2 && mgr->getAllActivities().size() == 4);

    // TC04 - TC06: Bien sat gio, trung khong bat buoc, khac ngay
    WorkTask* wtAdj = new WorkTask("WT03", "Nghi", "15/12/2026", "10:00", "10:30", "", false, "Ca nhan", false);
    mgr->addActivity(wtAdj);
    printResult("TC04 Bien cham khong tinh trung (10:00-10:30)", mgr->getAllActivities().size() == 5);

    WorkTask* wtNonMand = new WorkTask("WT04", "Trung thuong", "15/12/2026", "15:00", "16:30", "", false, "Phu", false);
    mgr->addActivity(wtNonMand);
    printResult("TC05 Trung 2 hoat dong khong bat buoc", mgr->getAllActivities().size() == 6);

    Event* evNextDay = new Event("EV03", "Thi ngay sau", "16/12/2026", "08:00", "10:00", "", false, "C32", true);
    mgr->addActivity(evNextDay);
    printResult("TC06 Cung khung gio khac ngay", mgr->getAllActivities().size() == 7);

    // TC07 & TC09: Bien tinh diem uu tien
    StudyTask stDec("ST_D", "A", "15/12/2026", "10:00", "11:00", "", false, "OOP", "15/12/2026 20:00", 0.3);
    StudyTask stOne("ST_1", "B", "15/12/2026", "10:00", "11:00", "", false, "OOP", "15/12/2026 20:00", 1.0);
    StudyTask stCap("ST_C", "C", "15/12/2026", "10:00", "11:00", "", false, "OOP", "15/12/2026 20:00", 150.0);
    printResult("TC07 Chuan hoa & chan tran trong so StudyTask",
                fabs(stDec.calculatePriorityScore() - 58.0) < 1e-9 &&
                fabs(stOne.calculatePriorityScore() - 100.0) < 1e-9 &&
                fabs(stCap.calculatePriorityScore() - 100.0) < 1e-9);

    Habit hbCap("HB_C", "Doc sach", "15/12/2026", "20:00", "20:30", "", false, {"Mon"}, 15);
    printResult("TC09 Chan tran thuong streak Habit (95.0)",
                fabs(hbCap.calculatePriorityScore() - 95.0) < 1e-9);

    // TC10: Qua dem & moc nhac qua 00:00
    Event evNight("EV_N", "Truc dem", "15/12/2026", "23:00", "01:00", "", false, "Lab", false);
    Event evZero("EV_0", "Su kien 0h", "15/12/2026", "00:10", "01:00", "", false, "Lab", false);
    printResult("TC10a Thoi luong qua nua dem (120 phut)", TimeUtils::getDuration(&evNight) == 120);
    printResult("TC10b Nhac nho qua 00:00 lui ngay",
                evZero.getReminderTime() == "14/12/2026 23:55",
                "Thuc te: " + evZero.getReminderTime());

    // TC11 - TC12: nullptr, gia tri am & ID khong ton tai
    PomodoroTimer timer(25, 5);
    timer.setDurations(-10, 0);
    timer.startSession(nullptr);
    timer.pause();
    timer.completeSession();
    wt1->logFocusTime(-20);
    mgr->addActivity(nullptr);
    mgr->setSortStrategy(nullptr);
    printResult("TC11 Chan nullptr & gia tri am Pomodoro",
                timer.getWorkDuration() == 25 && timer.getBreakDuration() == 5 &&
                wt1->getActualMinutesSpent() == 0 && mgr->getAllActivities().size() == 7);

    printResult("TC12 Tim/xoa ID khong ton tai",
                mgr->findById("XX99") == nullptr && !mgr->removeActivity("XX99"));

    // TC08: Kiem tra nguong bien Eisenhower (80 / 55 / 40 / 35)
    mgr->clearAll();
    Habit* q1 = new Habit("Q1", "Streak9", "15/12/2026", "06:00", "06:30", "", false, {"Mon"}, 8);
    q1->markCompletedToday();
    Event* q2 = new Event("Q2", "Khong bat buoc", "15/12/2026", "08:00", "09:00", "", false, "A", false);
    WorkTask* q3 = new WorkTask("Q3", "Thuong", "15/12/2026", "10:00", "11:00", "", false, "P", false, 25);
    Habit* q4 = new Habit("Q4", "Streak0", "15/12/2026", "12:00", "12:30", "", true, {"Mon"}, 0);
    mgr->addActivity(q1); mgr->addActivity(q2); mgr->addActivity(q3); mgr->addActivity(q4);
    vector<vector<Activity*>> mat = mgr->getEisenhowerMatrix();
    printResult("TC08 Nguong bien Eisenhower (80/55/40/35)",
                mat[0].size() == 1 && mat[1].size() == 1 && mat[2].size() == 1 && mat[3].size() == 1);

    // TC13 - TC14: Loi file & du lieu sai dinh dang
    vector<Activity*> missing = FileStorageHandler::loadFromFile("khong_ton_tai.txt");
    bool badSave = FileStorageHandler::saveToFile(mgr->getAllActivities(), "thu_muc_ao/out.txt");
    ofstream badShort("bad_short.txt");
    badShort << "\nEvent|EV99|Thieu cot\nStudyTask|ST98|Thieu|15/12/2026|08:00|09:00||0|OOP|16/12/2026 10:00\n";
    badShort.close();
    vector<Activity*> skipped = FileStorageHandler::loadFromFile("bad_short.txt");
    printResult("TC13 Loi mo file & bo qua dong thieu cot", missing.empty() && !badSave && skipped.empty());

    ofstream badNum("bad_num.txt");
    badNum << "StudyTask|ST99|Loi so|15/12/2026|08:00|09:00||0|OOP|16/12/2026 10:00|abc|0\n";
    badNum.close();
    bool crashed = false;
    try {
        vector<Activity*> r = FileStorageHandler::loadFromFile("bad_num.txt");
        for (Activity* a : r) delete a;
    } catch (const exception& ex) {
        crashed = true;
        printResult("TC14 Doc cot so bi loi ('abc')", false, string("Ngoai le chua bat: ") + ex.what());
    }
    if (!crashed) printResult("TC14 Doc cot so bi loi ('abc')", true);

    ScheduleManager::destroyInstance();
    return 0;
}
