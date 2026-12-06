#pragma once
#include "MonthType.h"

class DataTime {
public:
    class Time {
        int hour;
        int minute;

    public:
        Time(int hour, int minute);

        //гетери
        int get_hour() const;
        int get_minute() const;
        // кількість хвилин від початку доби (09:30 -> 570), -1 якщо час не задано
        int getFullTime() const;
    };

    DataTime(int day, MonthType month, int year, Time time);
    DataTime(int day, MonthType month, int year);

    //гетери
    int get_day() const;
    MonthType get_month() const;
    int get_year() const;
    Time get_time() const;
    bool has_time() const;

private:
    int day;
    MonthType month;
    int year;
    Time time{-1, -1};
};
