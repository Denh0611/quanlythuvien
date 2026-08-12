#include "utils/Date.h"
#include <ctime>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <cmath>

Date::Date(int d, int m, int y) : day(d), month(m), year(y) {}

Date Date::today() {
    time_t t = time(nullptr);
    tm* ltm = localtime(&t);
    return Date(ltm->tm_mday, ltm->tm_mon + 1, ltm->tm_year + 1900);
}

int Date::daysBetween(const Date& other) const {
    auto toTm = [](const Date& d) -> tm {
        tm t{};
        t.tm_mday = d.day;
        t.tm_mon = d.month - 1;
        t.tm_year = d.year - 1900;
        t.tm_isdst = -1;
        return t;
    };
    tm t1 = toTm(*this);
    tm t2 = toTm(other);
    time_t time1 = mktime(&t1);
    time_t time2 = mktime(&t2);
    double diff = difftime(time2, time1);
    return static_cast<int>(std::round(diff / 86400.0));
}

Date Date::addDays(int days) const {
    tm t{};
    t.tm_mday = day;
    t.tm_mon = month - 1;
    t.tm_year = year - 1900;
    t.tm_isdst = -1;
    time_t raw = mktime(&t) + (time_t)days * 86400;
    tm* lt = localtime(&raw);
    return Date(lt->tm_mday, lt->tm_mon + 1, lt->tm_year + 1900);
}

bool Date::operator>(const Date& other) const {
    if (year != other.year) return year > other.year;
    if (month != other.month) return month > other.month;
    return day > other.day;
}

bool Date::operator<(const Date& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

bool Date::operator==(const Date& other) const {
    return day == other.day && month == other.month && year == other.year;
}

std::string Date::toString() const {
    return std::to_string(day) + "/" + std::to_string(month) + "/" + std::to_string(year);
}

Date Date::parseDate(const std::string& s) {
    if (s.empty()) return Date();

    if (s.size() >= 10 && (s[4] == '-' || s[4] == '/')) {
        int y = std::atoi(s.substr(0, 4).c_str());
        int m = std::atoi(s.substr(5, 2).c_str());
        int d = std::atoi(s.substr(8, 2).c_str());
        if (y > 0 && m > 0 && d > 0) return Date(d, m, y);
    }

    std::stringstream ss(s);
    int d = 0, m = 0, y = 0;
    char sep1 = 0, sep2 = 0;
    if (ss >> d >> sep1 >> m >> sep2 >> y) {
        if (d > 0 && m > 0 && y > 0) return Date(d, m, y);
    }

    return Date();
}