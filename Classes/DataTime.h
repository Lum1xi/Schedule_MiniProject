#pragma once
#include "MonthType.h"

class DataTime {
public:
    class Time {
        int hour;
        int minute;

    public:
        Time(int hour, int minute) : hour(hour), minute(minute) {
        }

        int getFullTime() const {
            int to_return[2] = {hour, minute};
            return *to_return;


        };
    };

    DataTime(int day, MonthType month, int year, Time time) : day(day), month(month), year(year), time(time) {
    };
    DataTime(int day, MonthType month, int year) : day(day), month(month), year(year) {}
private:
    int day;
    MonthType month;
    int year;
    Time time{-1, -1};
};
