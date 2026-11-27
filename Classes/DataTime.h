#ifndef SCHEDULE_MINIPROJECT_TIME_H
#define SCHEDULE_MINIPROJECT_TIME_H
#include "MonthType.h"

class DataTime {
    class Time {
        int hour;
        int minute;

    public:
        Time(int hour, int minute) : hour(hour), minute(minute) {}

        int getFullTime() const;
    };

    int day;
    MonthType month;
    int year;
    Time time;

public:
    DataTime(int day, MonthType month, int year, Time time) : day(day), month(month), year(year), time(time) {}

    int getDataTime() const;

    const Time &getTime() const;
};


#endif
