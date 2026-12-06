#pragma once
#include "work_week.h"

#define MAX_LESSONS_PER_DAY 10
// у кожної пари може бути свій викладач, тому більше викладачів, ніж пар, не буде
#define MAX_PROFESSORS (DAYS_IN_WORK_WEEK * MAX_LESSONS_PER_DAY)

// Збереження тижня у бінарний файл і читання його назад.
//
// work_day зберігає лише адреси пар, а lesson - адресу викладача, тому під час
// читання файлу самі пари та викладачі мають десь жити. Вони живуть у масивах
// цього об'єкта, отже:
//   - schedule_file має існувати, поки використовується прочитаний тиждень;
//   - кожен load перезаписує ці масиви, тому один schedule_file - на один тиждень;
//   - копіювати schedule_file не варто: пари копії вказували б на викладачів оригіналу.
class schedule_file {
    Professor professors[MAX_PROFESSORS];
    int professors_count = 0;
    lesson lessons[DAYS_IN_WORK_WEEK][MAX_LESSONS_PER_DAY];

    // знаходить викладача з такими ПІБ або додає нового; nullptr, якщо місця немає
    Professor *find_or_add_professor(const char surname[], const char name[], const char patronymic[]);

public:
    // true - якщо файл успішно записано
    static bool save(const work_week &week, const char path[]);
    // true - якщо файл успішно прочитано; при помилці week не змінюється
    bool load(const char path[], work_week &week);
};
