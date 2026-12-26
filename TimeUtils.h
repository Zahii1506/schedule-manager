#ifndef TIMEUTILS_H
#define TIMEUTILS_H

#include "Activity.h"
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

namespace TimeUtils {
    inline int parseTimeToMinutes(const string& timeStr) {
        size_t colonPos = timeStr.find(':');
        if (colonPos == string::npos) return 0;
        try {
            int hh = stoi(timeStr.substr(0, colonPos));
            int mm = stoi(timeStr.substr(colonPos + 1));
            return hh * 60 + mm;
        } catch (...) {
            return 0;
        }
    }

    inline string formatMinutesToTime(int totalMin) {
        while (totalMin < 0) totalMin += 1440;
        totalMin %= 1440;
        int hh = totalMin / 60;
        int mm = totalMin % 60;
        ostringstream oss;
        oss << setw(2) << setfill('0') << hh << ":"
            << setw(2) << setfill('0') << mm;
        return oss.str();
    }

    inline long long toAbsoluteMinutes(const string& dateStr, const string& timeStr) {
        int d = 1, m = 1, y = 2026;
        size_t p1 = dateStr.find('/');
        size_t p2 = (p1 != string::npos) ? dateStr.find('/', p1 + 1) : string::npos;
        if (p1 != string::npos && p2 != string::npos) {
            try {
                d = stoi(dateStr.substr(0, p1));
                m = stoi(dateStr.substr(p1 + 1, p2 - p1 - 1));
                y = stoi(dateStr.substr(p2 + 1));
            } catch (...) {}
        }
        long long totalDays = (long long)y * 365 + (long long)m * 31 + d;
        return totalDays * 1440 + parseTimeToMinutes(timeStr);
    }

    inline int getDuration(const Activity* a) {
        if (!a) return 0;
        int startMin = parseTimeToMinutes(a->getStartTime());
        int endMin = parseTimeToMinutes(a->getEndTime());
        int diff = endMin - startMin;
        if (diff < 0) diff += 1440;
        return diff;
    }

    inline bool isOverlapping(const Activity* a, const Activity* b) {
        if (!a || !b || a->getDate() != b->getDate()) return false;
        int s1 = parseTimeToMinutes(a->getStartTime());
        int e1 = parseTimeToMinutes(a->getEndTime());
        int s2 = parseTimeToMinutes(b->getStartTime());
        int e2 = parseTimeToMinutes(b->getEndTime());
        return (s1 < e2) && (s2 < e1);
    }
}

#endif 