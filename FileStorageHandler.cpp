#include "FileStorageHandler.h"
#include "StudyTask.h"
#include "WorkTask.h"
#include "Habit.h"
#include "Event.h"
#include <fstream>
#include <sstream>
#include <iostream>

vector<string> FileStorageHandler::split(const string& line, char delimiter) {
    vector<string> tokens;
    if (line.empty()) return tokens;
    string token;
    istringstream stream(line);
    while (getline(stream, token, delimiter)) {
        tokens.push_back(token);
    }
    if (line.back() == delimiter) {
        tokens.push_back("");
    }
    return tokens;
}

bool FileStorageHandler::saveToFile(const vector<Activity*>& list, const string& filePath) {
    ofstream outFile(filePath);
    if (!outFile.is_open()) {
        cerr << "[Loi File] Khong the mo file de ghi: " << filePath << endl;
        return false;
    }

    for (const Activity* act : list) {
        if (act != nullptr) {
            outFile << act->toFileString() << "\n";
        }
    }

    outFile.close();
    return true;
}

vector<Activity*> FileStorageHandler::loadFromFile(const string& filePath) {
    vector<Activity*> loadedList;
    ifstream inFile(filePath);
    if (!inFile.is_open()) {
        cerr << "[Loi File] Khong tim thay hoac khong mo duoc file: " << filePath << endl;
        return loadedList;
    }

    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;

        vector<string> cols = split(line, '|');
        if (cols.size() < 8) continue;

        string type = cols[0];
        string id = cols[1];
        string title = cols[2];
        string date = cols[3];
        string startTime = cols[4];
        string endTime = cols[5];
        string description = cols[6];
        bool isCompleted = (cols[7] == "1");

        if (type == "StudyTask" && cols.size() >= 12) {
            string subject = cols[8];
            string deadline = cols[9];
            double weight = stod(cols[10]);
            int spent = stoi(cols[11]);
            loadedList.push_back(new StudyTask(id, title, date, startTime, endTime,
                                               description, isCompleted, subject, deadline, weight, spent));
        } else if (type == "WorkTask" && cols.size() >= 11) {
            string project = cols[8];
            bool urgent = (cols[9] == "1");
            int spent = stoi(cols[10]);
            loadedList.push_back(new WorkTask(id, title, date, startTime, endTime,
                                              description, isCompleted, project, urgent, spent));
        } else if (type == "Habit" && cols.size() >= 10) {
            vector<string> days = split(cols[8], ',');
            int streak = stoi(cols[9]);
            loadedList.push_back(new Habit(id, title, date, startTime, endTime,
                                           description, isCompleted, days, streak));
        } else if (type == "Event" && cols.size() >= 10) {
            string location = cols[8];
            bool mandatory = (cols[9] == "1");
            loadedList.push_back(new Event(id, title, date, startTime, endTime,
                                           description, isCompleted, location, mandatory));
        }
    }

    inFile.close();
    return loadedList;
}