#include "DataTime.h"

// ---------- DataTime::Time ----------

DataTime::Time::Time(int hour, int minute) : hour(hour), minute(minute) {
}

int DataTime::Time::get_hour() const {
    return hour;
}

int DataTime::Time::get_minute() const {
    return minute;
}

int DataTime::Time::getFullTime() const {
    if (hour < 0 || minute < 0) {
        return -1;
    }
    return hour * 60 + minute;
}

// ---------- DataTime ----------

DataTime::DataTime(int day, MonthType month, int year, Time time)
    : day(day), month(month), year(year), time(time) {
}

DataTime::DataTime(int day, MonthType month, int year) : day(day), month(month), year(year) {
}

int DataTime::get_day() const {
    return day;
}

MonthType DataTime::get_month() const {
    return month;
}

int DataTime::get_year() const {
    return year;
}

DataTime::Time DataTime::get_time() const {
    return time;
}

bool DataTime::has_time() const {
    return time.get_hour() >= 0 && time.get_minute() >= 0;
}
