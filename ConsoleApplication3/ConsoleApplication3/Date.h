#pragma once
#include <string>
#include <iostream>

class Date {
public:
    Date();
    Date(int year, int month, int day);
    static Date now();

    // Операторы сравнения
    bool operator<(const Date& other) const;
    bool operator==(const Date& other) const;
    bool operator<=(const Date& other) const;
    bool operator>=(const Date& other) const;
    bool operator>(const Date& other) const;

    std::string toString() const;

    int getYear() const;
    int getMonth() const;
    int getDay() const;

    friend std::ostream& operator<<(std::ostream& os, const Date& date);
    friend std::istream& operator>>(std::istream& is, Date& date);

private:
    int year, month, day;
};