#include "date.h"

#include <sstream>
#include <stdexcept>
#include <tuple>

namespace {

int daysIn(int month, int year) {
    if (month == 2) {
        const bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
        return isLeapYear ? 29 : 28;
    }
    return month == 4 || month == 6 || month == 9 || month == 11 ? 30 : 31;
}

}  // namespace

Date::Date(int month, int day, int year) : month_(month), day_(day), year_(year) {
    if (year < 1900 || year > 2200 || month < 1 || month > 12 || day < 1 || day > daysIn(month, year)) {
        throw std::invalid_argument("not a real date");
    }
}

Date Date::parse(const std::string& text) {
    std::istringstream in(text);
    int month = 0;
    int day = 0;
    int year = 0;
    char first = ' ';
    char second = ' ';
    if (!(in >> month >> first >> day >> second >> year) || first != '/' || second != '/' || !in.eof()) {
        throw std::invalid_argument("not a date like 5/14/2012");
    }
    return Date(month, day, year);
}

bool operator<(const Date& left, const Date& right) {
    return std::make_tuple(left.year(), left.month(), left.day()) <
           std::make_tuple(right.year(), right.month(), right.day());
}

std::ostream& operator<<(std::ostream& out, const Date& date) {
    return out << date.month() << "/" << date.day() << "/" << date.year();
}
