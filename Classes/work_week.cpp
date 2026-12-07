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

std::ostream &operator<<(std::ostream &out, const work_week &week) {
    static const char *const day_names[DAYS_IN_WORK_WEEK] = {
        "Понеділок", "Вівторок", "Середа", "Четвер", "П'ятниця", "Субота"
    };
    out << "Тиждень №" << week.week_number << "\n";
    for (int i = 0; i < DAYS_IN_WORK_WEEK; i++) {
        out << day_names[i] << ":" << week.days[i];
    }
    return out;
}
