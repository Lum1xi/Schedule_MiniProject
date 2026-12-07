#pragma once
#include <ostream>
#include "MonthType.h"

class lesson;

class DataTime {
    friend class schedule_file;
    friend std::ostream &operator<<(std::ostream &out, const lesson &item);

public:
    class Time {
        friend class schedule_file;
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

    bool has_time() const;

private:
    int day;
    MonthType month;
    int year;
    Time time{-1, -1};
};
