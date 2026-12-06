#include "schedule_file.h"
#include <cstring>
#include <fstream>
using namespace std;

// Будова файлу (усі числа - int):
//   "SCHD"                         - підпис, щоб відрізнити наш файл від чужого
//   номер тижня
//   6 разів (понеділок..субота):
//     дата дня                     - day, month, year, hour, minute
//     кількість пар
//     для кожної пари:
//       назва                      - char[LIST_SIZE]
//       тип пари
//       прізвище, ім'я, по батькові - 3 x char[PROFESSOR_NAME_SIZE]
//       початок, кінець            - як дата дня

static const char FILE_SIGNATURE[4] = {'S', 'C', 'H', 'D'};

// ---------- запис ----------

static void write_int(ofstream &out, int value) {
    out.write(reinterpret_cast<const char *>(&value), sizeof(value));
}

static void write_text(ofstream &out, const char text[], int size) {
    out.write(text, size);
}

static void write_date(ofstream &out, const DataTime &date) {
    write_int(out, date.get_day());
    write_int(out, static_cast<int>(date.get_month()));
    write_int(out, date.get_year());
    write_int(out, date.get_time().get_hour());
    write_int(out, date.get_time().get_minute());
}

static void write_lesson(ofstream &out, const lesson &item) {
    const Professor &professor = item.get_professor();
    write_text(out, item.get_name_of_lesson(), LIST_SIZE);
    write_int(out, static_cast<int>(item.get_lesson_type()));
    write_text(out, professor.get_surname(), PROFESSOR_NAME_SIZE);
    write_text(out, professor.get_name(), PROFESSOR_NAME_SIZE);
    write_text(out, professor.get_patronymic(), PROFESSOR_NAME_SIZE);
    write_date(out, item.get_lesson_Start());
    write_date(out, item.get_lesson_End());
}

// ---------- читання ----------

static bool read_int(ifstream &in, int &value) {
    in.read(reinterpret_cast<char *>(&value), sizeof(value));
    return static_cast<bool>(in);
}

static bool read_text(ifstream &in, char text[], int size) {
    in.read(text, size);
    text[size - 1] = '\0'; // на випадок зіпсованого файлу
    return static_cast<bool>(in);
}

static bool read_date(ifstream &in, DataTime &date) {
    int day, month, year, hour, minute;
    if (!read_int(in, day) || !read_int(in, month) || !read_int(in, year) ||
        !read_int(in, hour) || !read_int(in, minute)) {
        return false;
    }
    if (month < 1 || month > 12) {
        return false;
    }
    if (hour < 0 || minute < 0) {
        date = DataTime(day, static_cast<MonthType>(month), year); // час не задано
    } else {
        date = DataTime(day, static_cast<MonthType>(month), year, DataTime::Time(hour, minute));
    }
    return true;
}

// ---------- schedule_file ----------

Professor *schedule_file::find_or_add_professor(const char surname[], const char name[], const char patronymic[]) {
    // однаковий викладач у файлі -> один об'єкт Professor у пам'яті
    for (int i = 0; i < professors_count; i++) {
        if (professors[i].is_same(surname, name, patronymic)) {
            return &professors[i];
        }
    }
    if (professors_count >= MAX_PROFESSORS) {
        return nullptr;
    }
    professors[professors_count] = Professor(surname, name, patronymic);
    professors_count++;
    return &professors[professors_count - 1];
}

bool schedule_file::save(const work_week &week, const char path[]) {
    const work_day *days = week.get_days();

    // файл, який потім не вдасться прочитати, не записуємо
    for (int i = 0; i < work_week::get_days_count(); i++) {
        if (days[i].get_lessons_count() > MAX_LESSONS_PER_DAY) {
            return false;
        }
    }

    ofstream out(path, ios::binary);
    if (!out) {
        return false;
    }

    out.write(FILE_SIGNATURE, sizeof(FILE_SIGNATURE));
    write_int(out, week.get_week_number());

    for (int i = 0; i < work_week::get_days_count(); i++) {
        const lesson *day_lessons = days[i].get_list_of_lessons();
        int lessons_count = (day_lessons == nullptr) ? 0 : days[i].get_lessons_count();

        write_date(out, days[i].get_new_data_time());
        write_int(out, lessons_count);
        for (int j = 0; j < lessons_count; j++) {
            write_lesson(out, day_lessons[j]);
        }
    }

    out.close();
    return !out.fail();
}

bool schedule_file::load(const char path[], work_week &week) {
    ifstream in(path, ios::binary);
    if (!in) {
        return false;
    }

    char signature[sizeof(FILE_SIGNATURE)];
    in.read(signature, sizeof(signature));
    if (!in || memcmp(signature, FILE_SIGNATURE, sizeof(signature)) != 0) {
        return false;
    }

    // тиждень збираємо окремо і віддаємо лише тоді, коли весь файл прочитано без помилок
    work_week result;
    professors_count = 0;

    int week_number;
    if (!read_int(in, week_number)) {
        return false;
    }
    result.set_week_number(week_number);

    const int max_lesson_type = static_cast<int>(lessonType::Elective_course);

    for (int i = 0; i < work_week::get_days_count(); i++) {
        DataTime date(0, MonthType::January, 0);
        int lessons_count;
        if (!read_date(in, date) || !read_int(in, lessons_count) ||
            lessons_count < 0 || lessons_count > MAX_LESSONS_PER_DAY) {
            return false;
        }

        for (int j = 0; j < lessons_count; j++) {
            char name[LIST_SIZE];
            int type;
            char surname[PROFESSOR_NAME_SIZE];
            char first_name[PROFESSOR_NAME_SIZE];
            char patronymic[PROFESSOR_NAME_SIZE];
            DataTime start(0, MonthType::January, 0);
            DataTime end(0, MonthType::January, 0);

            if (!read_text(in, name, LIST_SIZE) ||
                !read_int(in, type) || type < 1 || type > max_lesson_type ||
                !read_text(in, surname, PROFESSOR_NAME_SIZE) ||
                !read_text(in, first_name, PROFESSOR_NAME_SIZE) ||
                !read_text(in, patronymic, PROFESSOR_NAME_SIZE) ||
                !read_date(in, start) || !read_date(in, end)) {
                return false;
            }

            Professor *professor = find_or_add_professor(surname, first_name, patronymic);
            if (professor == nullptr) {
                return false;
            }
            lessons[i][j] = lesson(name, static_cast<lessonType>(type), *professor, start, end);
        }

        // lessons[i] - масив пар цього дня, work_day запам'ятовує його адресу
        result.set_day(static_cast<WeekDayType>(i + 1), work_day(lessons[i], lessons_count, date));
    }

    week = result;
    return true;
}
