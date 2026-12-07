#pragma once
#include "lesson.h"

class work_day {
    friend class schedule_file;
    friend std::ostream &operator<<(std::ostream &out, const work_day &day);

    lesson *list_of_lessons = nullptr;
    int lessons_count = 0;
    DataTime DayDataTime;
    public:

    work_day();
    work_day(const DataTime& time);
    work_day(lesson &one_lesson, const DataTime& time);
    work_day(lesson list_of_lessons[], int lessons_count, const DataTime& time);

    void set_new_list_of_lessons(lesson &one_lesson);
    void set_new_list_of_lessons(lesson new_list_of_lessons[], int new_lessons_count);
    void set_new_data_time(const DataTime& time);
};
