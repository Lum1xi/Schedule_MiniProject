#include "work_day.h"

work_day::work_day() : list_of_lessons(nullptr), lessons_count(0), DayDataTime(0, MonthType::January, 0) {
}

work_day::work_day(const DataTime &time) : list_of_lessons(nullptr), lessons_count(0), DayDataTime(time) {
}

work_day::work_day(lesson &one_lesson, const DataTime &time) :
    list_of_lessons(&one_lesson),
    lessons_count(1),
    DayDataTime(time)
{}

work_day::work_day(lesson list_of_lessons[], int lessons_count, const DataTime &time) :
    DayDataTime(time)
{
    set_new_list_of_lessons(list_of_lessons, lessons_count);
}

//сетери
void work_day::set_new_list_of_lessons(lesson &one_lesson) {
    list_of_lessons = &one_lesson;
    lessons_count = 1;
}

void work_day::set_new_list_of_lessons(lesson new_list_of_lessons[], int new_lessons_count) {
    if (new_list_of_lessons == nullptr || new_lessons_count <= 0) {
        list_of_lessons = nullptr;
        lessons_count = 0;
        return;
    }
    list_of_lessons = new_list_of_lessons;
    lessons_count = new_lessons_count;
}

void work_day::set_new_data_time(const DataTime &time) {
    DayDataTime = time;
}

//гетери
DataTime work_day::get_new_data_time() const {
    return DayDataTime;
}

lesson *work_day::get_list_of_lessons() const {
    return list_of_lessons;
}

int work_day::get_lessons_count() const {
    return lessons_count;
}
