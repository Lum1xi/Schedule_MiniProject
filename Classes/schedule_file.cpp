#include "schedule_file.h"
#include <cstring>
using namespace std;

static const char FILE_SIGNATURE[4] = {'S', 'C', 'H', 'D'};

template <typename T>
static void write_raw(ofstream &out, const T &value) {
    out.write(reinterpret_cast<const char *>(&value), sizeof(value));
}

template <typename T>
static bool read_raw(ifstream &in, T &value) {
    in.read(reinterpret_cast<char *>(&value), sizeof(value));
    return static_cast<bool>(in);
}

template <int N>
static bool read_text(ifstream &in, char (&text)[N]) {
    in.read(text, N);
    text[N - 1] = '\0'; // на випадок зіпсованого файлу
    return static_cast<bool>(in);
}

void schedule_file::write_date(ofstream &out, const DataTime &date) {
    write_raw(out, date.day);
    write_raw(out, date.month);
    write_raw(out, date.year);
    write_raw(out, date.time.hour);
    write_raw(out, date.time.minute);
}

void schedule_file::write_lesson(ofstream &out, const lesson &item) {
    write_raw(out, item.name_of_lesson);
    write_raw(out, item.lesson_type);
    write_raw(out, item.professor->surname);
    write_raw(out, item.professor->name);
    write_raw(out, item.professor->patronymic);
    write_date(out, item.lesson_Start);
    write_date(out, item.lesson_End);
}

bool schedule_file::read_date(ifstream &in, DataTime &date) {
    if (!read_raw(in, date.day) || !read_raw(in, date.month) || !read_raw(in, date.year) ||
        !read_raw(in, date.time.hour) || !read_raw(in, date.time.minute)) {
        return false;
    }
    int month = static_cast<int>(date.month);
    return month >= 1 && month <= 12;
}

bool schedule_file::read_lesson(ifstream &in, lesson &item) {
    Professor professor;
    if (!read_text(in, item.name_of_lesson) || !read_raw(in, item.lesson_type) ||
        !read_text(in, professor.surname) || !read_text(in, professor.name) ||
        !read_text(in, professor.patronymic) ||
        !read_date(in, item.lesson_Start) || !read_date(in, item.lesson_End)) {
        return false;
    }
    int type = static_cast<int>(item.lesson_type);
    if (type < 1 || type > static_cast<int>(lessonType::Elective_course)) {
        return false;
    }
    Professor *found = find_or_add_professor(professor);
    if (found == nullptr) {
        return false;
    }
    item.professor = found;
    return true;
}

Professor *schedule_file::find_or_add_professor(const Professor &professor) {
    for (int i = 0; i < professors_count; i++) {
        if (professors[i].is_same(professor.surname, professor.name, professor.patronymic)) {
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
        write_date(out, day.DayDataTime);
        write_raw(out, count);
        for (int j = 0; j < count; j++) {
            write_lesson(out, day.list_of_lessons[j]);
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
        if (!read_date(in, day.DayDataTime) || !read_raw(in, day.lessons_count) ||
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
