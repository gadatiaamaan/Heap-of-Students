#ifndef DATE_H
#define DATE_H

#include <ostream>
#include <string>

// A calendar date. It can't hold one that doesn't exist, such as 2/30/2000.
class Date {
public:
    Date(int month, int day, int year);         // Throws std::invalid_argument
    static Date parse(const std::string& text);  // Reads month/day/year. Throws std::invalid_argument

    int month() const { return month_; }
    int day() const { return day_; }
    int year() const { return year_; }

private:
    int month_;
    int day_;
    int year_;
};

bool operator<(const Date& left, const Date& right);
std::ostream& operator<<(std::ostream& out, const Date& date);

#endif
