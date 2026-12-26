#ifndef FILESTORAGEHANDLER_H
#define FILESTORAGEHANDLER_H

#include <vector>
#include <string>
#include "Activity.h"

using namespace std;

class FileStorageHandler {
private:
    static vector<string> split(const string& line, char delimiter);

public:
    static bool saveToFile(const vector<Activity*>& list, const string& filePath);
    static vector<Activity*> loadFromFile(const string& filePath);
};

#endif 