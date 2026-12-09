#pragma once
#include <istream>
#include <ostream>
#include "MonthType.h"

class DataTime {
public:
    class Time {
        friend std::ostream &operator<<(std::ostream &out, const Time &time);

        int hour;
        int minute;

    public:
        Time(int hour, int minute);

        int get_hour() const;
        int get_minute() const;
    };

    DataTime(int day, MonthType month, int year, Time time);
    DataTime(int day, MonthType month, int year);

    Time get_time() const;
    bool has_time() const;

    void write(std::ostream &out) const;
    bool read(std::istream &in);

private:
    int day;
    MonthType month;
    int year;
    Time time{-1, -1};
};
