#include "Utils.h"
#include "Types.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>

namespace css {

std::string trim(const std::string& s) {
    auto first = std::find_if_not(s.begin(), s.end(), [](unsigned char c) {
        return std::isspace(c);
    });
    auto last = std::find_if_not(s.rbegin(), s.rend(), [](unsigned char c) {
        return std::isspace(c);
    }).base();
    if (first >= last) return "";
    return std::string(first, last);
}

std::string readLineTrimmed() {
    std::string line;
    std::getline(std::cin, line);
    return trim(line);
}

bool readInt(int& out) {
    std::string line = readLineTrimmed();
    if (line.empty()) return false;
    try {
        std::size_t pos = 0;
        int value = std::stoi(line, &pos);
        if (pos != line.size()) return false;
        out = value;
        return true;
    } catch (...) {
        return false;
    }
}

bool isValidUsername(const std::string& name) {
    if (name.empty() || name.size() > 32) return false;
    for (unsigned char c : name) {
        if (!std::isalnum(c) && c != '_') return false;
    }
    return true;
}

bool TimeSlot::overlaps(const TimeSlot& other) const {
    if (dayOfWeek != other.dayOfWeek) return false;
    return startSection <= other.endSection && other.startSection <= endSection;
}

bool TimeSlot::isValid() const {
    return dayOfWeek >= 1 && dayOfWeek <= 7 &&
           startSection >= 1 && startSection <= 12 &&
           endSection >= startSection && endSection <= 12;
}

std::string TimeSlot::toString() const {
    return "周" + std::to_string(dayOfWeek) + " 第" + std::to_string(startSection) +
           "-" + std::to_string(endSection) + "节";
}

} // namespace css
