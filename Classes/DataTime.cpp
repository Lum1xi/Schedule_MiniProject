#include "DataTime.h"
#include "binary_io.h"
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

DataTime::Time DataTime::get_time() const {
    return time;
}

bool DataTime::has_time() const {
    return time.get_hour() >= 0 && time.get_minute() >= 0;
}

void DataTime::write(std::ostream &out) const {
    write_raw(out, day);
    write_raw(out, month);
    write_raw(out, year);
    write_raw(out, time.get_hour());
    write_raw(out, time.get_minute());
}

bool DataTime::read(std::istream &in) {
    int hour, minute;
    if (!read_raw(in, day) || !read_raw(in, month) || !read_raw(in, year) ||
        !read_raw(in, hour) || !read_raw(in, minute)) {
        return false;
    }
    time = Time(hour, minute);
    return month >= MonthType::January && month <= MonthType::December;
}

std::ostream &operator<<(std::ostream &out, const DataTime::Time &time) {
    char old_fill = out.fill('0');
    out << std::setw(2) << time.hour << ":" << std::setw(2) << time.minute;
    out.fill(old_fill);
    return out;
}
