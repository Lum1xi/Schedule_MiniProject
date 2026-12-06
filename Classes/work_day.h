#pragma once
#include "lesson.h"

class work_day {
    lesson *list_of_lessons = nullptr;
    DataTime DayDataTime;
    public:
    work_day();
    work_day(const DataTime& time);
    work_day(lesson &list_of_lessons, const DataTime& time);

    //сетери
    void set_new_list_of_lessons(lesson &list_of_lessons) {
        list_of_lessons = list_of_lessons;
    };
    void set_new_data_time(const DataTime& time);

    DataTime get_new_data_time() const {return DayDataTime;};
    lesson *get_list_of_lessons() const {return list_of_lessons;};
};
