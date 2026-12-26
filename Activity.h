#ifndef ACTIVITY_H
#define ACTIVITY_H

#include <iostream>
#include <string>

using namespace std;

class Activity {
protected:
    string id;          // Mã hoạt động (VD: ACT01)
    string title;       // Tên hoạt động / Tiêu đề
    string date;        // Ngày thực hiện (DD/MM/YYYY)
    string startTime;   // Giờ bắt đầu (HH:MM)
    string endTime;     // Giờ kết thúc (HH:MM)
    string description; // Mô tả chi tiết / Ghi chú
    bool isCompleted;   // Trạng thái hoàn thành (true: Xong, false: Chưa xong)

public:
    // Constructors & Virtual Destructor
    Activity();
    Activity(string id, string title, string date, string startTime, string endTime, string description = "", bool isCompleted = false);
    virtual ~Activity(); // Hàm hủy ảo bắt buộc có ở lớp cha

    // Getters
    string getId() const;
    string getTitle() const;
    string getDate() const;
    string getStartTime() const;
    string getEndTime() const;
    string getDescription() const;
    bool getIsCompleted() const;

    // Setters
    void setId(string id);
    void setTitle(string title);
    void setDate(string date);
    void setStartTime(string startTime);
    void setEndTime(string endTime);
    void setDescription(string description);
    void setIsCompleted(bool status);

    // Các phương thức ảo (Virtual) để lớp con ghi đè (Override)
    virtual void input();               // Nhập thông tin từ bàn phím
    virtual void display() const;       // Hiển thị thông tin ra màn hình
    virtual string getType() const;     // Trả về loại hoạt động (Học tập, Cá nhân...)
    virtual string toFileString() const;// Chuyển dữ liệu thành chuỗi để lưu file (CSV/TXT)
};

#endif // ACTIVITY_H
