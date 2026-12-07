#pragma once
#include "work_day.h"
#include "WeekDayType.h"
#define DAYS_IN_WORK_WEEK 6

class work_week {
    friend class schedule_file;
    friend std::ostream &operator<<(std::ostream &out, const work_week &week);

    work_day days[DAYS_IN_WORK_WEEK];
    int week_number;

    static int to_index(WeekDayType day);

public:
    work_week();
    work_week(int week_number);
    work_week(const work_day new_days[], int week_number);

    void set_day(WeekDayType day, const work_day& new_day);
    void set_days(const work_day new_days[]);
    void set_week_number(int new_week_number);
};
