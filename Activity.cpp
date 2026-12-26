#include "Activity.h"
#include <iostream>
// Constructor mặc định
Activity::Activity() {
    this->id = "";
    this->title = "";
    this->date = "";
    this->startTime = "";
    this->endTime = "";
    this->description = "";
    this->isCompleted = false;
}

// Constructor đầy đủ tham số
Activity::Activity(string id, string title, string date, string startTime, string endTime, string description, bool isCompleted) {
    this->id = id;
    this->title = title;
    this->date = date;
    this->startTime = startTime;
    this->endTime = endTime;
    this->description = description;
    this->isCompleted = isCompleted;
}

// Virtual Destructor
Activity::~Activity() {}

// --- GETTERS ---
string Activity::getId() const { return id; }
string Activity::getTitle() const { return title; }
string Activity::getDate() const { return date; }
string Activity::getStartTime() const { return startTime; }
string Activity::getEndTime() const { return endTime; }
string Activity::getDescription() const { return description; }
bool Activity::getIsCompleted() const { return isCompleted; }

// --- SETTERS ---
void Activity::setId(string id) { this->id = id; }
void Activity::setTitle(string title) { this->title = title; }
void Activity::setDate(string date) { this->date = date; }
void Activity::setStartTime(string startTime) { this->startTime = startTime; }
void Activity::setEndTime(string endTime) { this->endTime = endTime; }
void Activity::setDescription(string description) { this->description = description; }
void Activity::setIsCompleted(bool status) { this->isCompleted = status; }

// --- CÁC PHƯƠNG THỨC NGHIỆP VỤ ---

void Activity::input() {
    cout << "Nhap ma hoat dong: ";
    getline(cin >> ws, id); // ws giúp xóa bộ nhớ đệm trước khi nhập chuỗi

    cout << "Nhap ten hoat dong: ";
    getline(cin, title);

    cout << "Nhap ngay (DD/MM/YYYY): ";
    getline(cin, date);

    cout << "Nhap gio bat dau (HH:MM): ";
    getline(cin, startTime);

    cout << "Nhap gio ket thuc (HH:MM): ";
    getline(cin, endTime);

    cout << "Nhap mo ta/ghi chu: ";
    getline(cin, description);

    isCompleted = false; // Mặc định khi mới tạo là chưa hoàn thành
}

void Activity::display() const {
    cout << "[" << getType() << "] " << id << " - " << title << endl;
    cout << "   Thoi gian: " << date << " | " << startTime << " - " << endTime << endl;
    cout << "   Trang thai: " << (isCompleted ? "Da hoan thanh" : "Chua hoan thanh") << endl;
    if (!description.empty()) {
        cout << "   Ghi chu: " << description << endl;
    }
}

string Activity::getType() const {
    return "Chung";
}

string Activity::toFileString() const {
    // Định dạng lưu file phân cách bởi dấu gạch đứng '|'
    return getType() + "|" + id + "|" + title + "|" + date + "|" + 
           startTime + "|" + endTime + "|" + description + "|" + (isCompleted ? "1" : "0");
}
