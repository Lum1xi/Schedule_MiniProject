#include "work_week.h"

int work_week::to_index(WeekDayType day) {
    return static_cast<int>(day) - 1;
}

work_week::work_week() : week_number(0) {
}

work_week::work_week(int week_number) : week_number(week_number) {
}

work_week::work_week(const work_day new_days[], int week_number) : week_number(week_number) {
    set_days(new_days);
}

//сетери
void work_week::set_day(WeekDayType day, const work_day &new_day) {
    days[to_index(day)] = new_day;
}

void work_week::set_days(const work_day new_days[]) {
    for (int i = 0; i < DAYS_IN_WORK_WEEK; i++) {
        days[i] = new_days[i];
    }
}

void work_week::set_week_number(int new_week_number) {
    week_number = new_week_number;
}

//гетери
work_day work_week::get_day(WeekDayType day) const {
    return days[to_index(day)];
}

const work_day *work_week::get_days() const {
    return days;
}

int work_week::get_week_number() const {
    return week_number;
}

int work_week::get_days_count() {
    return DAYS_IN_WORK_WEEK;
}
