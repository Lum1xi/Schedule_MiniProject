#pragma once
#include <fstream>
#include "work_week.h"

#define MAX_LESSONS_PER_DAY 10
#define MAX_PROFESSORS (DAYS_IN_WORK_WEEK * MAX_LESSONS_PER_DAY)

class schedule_file {
    Professor professors[MAX_PROFESSORS];
    int professors_count = 0;
    lesson lessons[DAYS_IN_WORK_WEEK][MAX_LESSONS_PER_DAY];

    static void write_date(std::ofstream &out, const DataTime &date);
    static void write_lesson(std::ofstream &out, const lesson &item);
    static bool read_date(std::ifstream &in, DataTime &date);
    bool read_lesson(std::ifstream &in, lesson &item);
    Professor *find_or_add_professor(const Professor &professor);

public:
    static bool save(const work_week &week, const char path[]);
    bool load(const char path[], work_week &week);
};
