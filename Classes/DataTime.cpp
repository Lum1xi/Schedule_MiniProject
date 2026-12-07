#include "DataTime.h"
#include <iomanip>

DataTime::Time::Time(int hour, int minute) : hour(hour), minute(minute) {
}

int DataTime::Time::get_hour() const {
    return hour;
}

int DataTime::Time::get_minute() const {
    return minute;
}

DataTime::DataTime(int day, MonthType month, int year, Time time)
    : day(day), month(month), year(year), time(time) {
}

DataTime::DataTime(int day, MonthType month, int year) : day(day), month(month), year(year) {
}

bool DataTime::has_time() const {
    return time.get_hour() >= 0 && time.get_minute() >= 0;
}

std::ostream &operator<<(std::ostream &out, const DataTime::Time &time) {
    char old_fill = out.fill('0');
    out << std::setw(2) << time.hour << ":" << std::setw(2) << time.minute;
    out.fill(old_fill);
    return out;
}
