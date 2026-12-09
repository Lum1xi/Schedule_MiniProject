#include "schedule_file.h"
#include "binary_io.h"
#include <cstring>
#include <fstream>
using namespace std;

static const char FILE_SIGNATURE[4] = {'S', 'C', 'H', 'D'};

bool schedule_file::read_lesson(istream &in, lesson &item) {
    Professor professor;
    if (!item.read(in, professor)) {
        return false;
    }
    Professor *found = find_or_add_professor(professor);
    if (found == nullptr) {
        return false;
    }
    item.set_professor(*found);
    return true;
}

Professor *schedule_file::find_or_add_professor(const Professor &professor) {
    for (int i = 0; i < professors_count; i++) {
        if (professors[i].is_same(professor)) {
            return &professors[i];
        }
    }
    if (professors_count >= MAX_PROFESSORS) {
        return nullptr;
    }
    professors[professors_count] = professor;
    return &professors[professors_count++];
}

bool schedule_file::save(const work_week &week, const char path[]) {
    for (const work_day &day : week.days) {
        if (day.lessons_count > MAX_LESSONS_PER_DAY) {
            return false;
        }
    }

    ofstream out(path, ios::binary);
    if (!out) {
        return false;
    }

    write_raw(out, FILE_SIGNATURE);
    write_raw(out, week.week_number);
    for (const work_day &day : week.days) {
        int count = (day.list_of_lessons == nullptr) ? 0 : day.lessons_count;
        day.DayDataTime.write(out);
        write_raw(out, count);
        for (int j = 0; j < count; j++) {
            day.list_of_lessons[j].write(out);
        }
    }

    out.close();
    return !out.fail();
}

bool schedule_file::load(const char path[], work_week &week) {
    ifstream in(path, ios::binary);
    char signature[sizeof(FILE_SIGNATURE)];
    if (!read_raw(in, signature) || memcmp(signature, FILE_SIGNATURE, sizeof(signature)) != 0) {
        return false;
    }

    work_week result;
    professors_count = 0;
    if (!read_raw(in, result.week_number)) {
        return false;
    }

    for (int i = 0; i < DAYS_IN_WORK_WEEK; i++) {
        work_day &day = result.days[i];
        if (!day.DayDataTime.read(in) || !read_raw(in, day.lessons_count) ||
            day.lessons_count < 0 || day.lessons_count > MAX_LESSONS_PER_DAY) {
            return false;
        }
        for (int j = 0; j < day.lessons_count; j++) {
            if (!read_lesson(in, lessons[i][j])) {
                return false;
            }
        }
        day.list_of_lessons = (day.lessons_count > 0) ? lessons[i] : nullptr;
    }

    week = result;
    return true;
}
