#define _CRT_SECURE_NO_WARNINGS

#include "Date.h"
#include <sstream>
#include <iomanip>
#include <ctime>

Date::Date() : year(1970), month(1), day(1) {}

Date::Date(int year, int month, int day) : year(year), month(month), day(day) {}

Date Date::now() {
    time_t t = time(nullptr);
    struct tm* tm = localtime(&t);
    return Date(tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday);
}

bool Date::operator<(const Date& other) const {
    if (year != other.year) return year < other.year;
    if (month != other.month) return month < other.month;
    return day < other.day;
}

bool Date::operator==(const Date& other) const {
    return year == other.year && month == other.month && day == other.day;
}

bool Date::operator<=(const Date& other) const {
    return (*this < other) || (*this == other);
}

bool Date::operator>=(const Date& other) const {
    return !(*this < other);
}

bool Date::operator>(const Date& other) const {
    return !(*this <= other);
}

std::string Date::toString() const {
    std::ostringstream oss;
    oss << year << "-" << month << "-" << day;
    return oss.str();
}

int Date::getYear() const { return year; }
int Date::getMonth() const { return month; }
int Date::getDay() const { return day; }

std::ostream& operator<<(std::ostream& os, const Date& date) {
    os << date.toString();
    return os;
}

std::istream& operator>>(std::istream& is, Date& date) {
    char dash1, dash2;
    is >> date.year >> dash1 >> date.month >> dash2 >> date.day;
    return is;
}