#pragma once
#include "work_day.h"
#include "WeekDayType.h"
#define DAYS_IN_WORK_WEEK 6

class work_week {
    work_day days[DAYS_IN_WORK_WEEK];
    int week_number;

    // Monday = 1 -> індекс 0, ..., Saturday = 6 -> індекс 5
    static int to_index(WeekDayType day);

public:
    work_week();
    work_week(int week_number);
    work_week(const work_day new_days[], int week_number);

    //сетери
    void set_day(WeekDayType day, const work_day& new_day);
    void set_days(const work_day new_days[]);
    void set_week_number(int new_week_number);

    //гетери
    work_day get_day(WeekDayType day) const;
    const work_day *get_days() const;
    int get_week_number() const;
    static int get_days_count();
};
