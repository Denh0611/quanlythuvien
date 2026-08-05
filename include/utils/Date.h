#ifndef DATE_H
#define DATE_H

#include <string>

class Date {
private:
    int day, month, year;

public:
    Date(int d = 1, int m = 1, int y = 2000);
    static Date today();
    static Date parseDate(const std::string& s); // Định dạng "yyyy-MM-dd"

    int daysBetween(const Date& other) const;
    Date addDays(int days) const;

    bool operator>(const Date& other) const;
    bool operator<(const Date& other) const;
    bool operator==(const Date& other) const;

    std::string toString() const;

    int getDay() const { return day; }
    int getMonth() const { return month; }
    int getYear() const { return year; }
};

#endif