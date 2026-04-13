#include <exception>
#include <iostream>
#include <ostream>
#include <string>
//
// Created by danil on 13.04.2026.
//
class DateException : public std::out_of_range {
private:
    const char* what_;
    int day;
    int month;
    int year;
public:
    DateException(const char* ch, int day, int month, int year) : out_of_range(ch) {
        what_ = ch;
        this->day = day;
        this->month = month;
        this->year = year;
    }
    const char* what() const noexcept override {
        return what_;
    }
    void error_print() {
        std::cout << what_ << ": " << day << "." << month << "." << year << std::endl;
    }
};

class Date {
private:
    int day;
    int month;
    int year;
public:
    Date(int day, int month, int year) {
        if (check(day,month,year)) {std::cout<<"Failed to create date"<<std::endl; throw DateException("Invalid date", day, month, year);}
        this->day = day;
        this->month = month;
        this->year = year;
        std::cout<<"Successfully created date"<<std::endl;
    }
    void print() {
        std::cout << day << "." << month << "." << year << std::endl;
    }
    bool check(int day, int month, int year) {
        if (month<1 || month>12 || day<1) return 1;
        bool leap_year = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
        if (month==2 && day>28+leap_year) return 1;
        if ((month == 4 || month == 6 || month == 9 || month == 11)&& day>30) return 1;
        if (day>31) return 1;
        return 0;
    }
};

int main() {
    try {
        Date date1(29, 2, 2013);
        date1.print();
    } catch (const std::out_of_range e) {
        std::cout<<e.what()<<std::endl;
    }
    std::cout<<std::endl;

    try {
        Date date2(32, 12, 2016);
        date2.print();
    } catch (DateException e) {
        e.error_print();
    }
    std::cout<<std::endl;

    try {
        Date date2(29, 02, 04);
        date2.print();
    } catch (DateException e) {
        e.error_print();
    }
    return 0;
}
