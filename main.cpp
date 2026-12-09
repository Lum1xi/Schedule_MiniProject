#include <iostream>
#include "Classes/schedule_file.h"
using namespace std;

#ifdef _WIN32
#include <windows.h>
#endif

#define FILE_NAME "schedule.bin"
#define PAIRS_PER_DAY 4

DataTime december(int day) {
    return DataTime(day, MonthType::December, 2026);
}

// pair - номер пари за розкладом дзвінків, від 1 до PAIRS_PER_DAY
lesson make_lesson(const char name[], lessonType type, Professor &professor, int day, int pair) {
    static const DataTime::Time starts[PAIRS_PER_DAY] = {{8, 30}, {10, 5}, {11, 40}, {13, 15}};
    static const DataTime::Time ends[PAIRS_PER_DAY] = {{9, 50}, {11, 25}, {13, 0}, {14, 35}};
    return lesson(name, type, professor,
                  DataTime(day, MonthType::December, 2026, starts[pair - 1]),
                  DataTime(day, MonthType::December, 2026, ends[pair - 1]));
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    Professor ivanenko("Іваненко", "Іван", "Іванович");
    Professor petrenko("Петренко", "Петро", "Петрович");
    Professor kovalenko("Коваленко", "Олена", "Сергіївна");

    lesson monday[] = {
        make_lesson("Вища математика", lessonType::Lecture, ivanenko, 14, 1),
        make_lesson("Програмування", lessonType::Lecture, petrenko, 14, 2),
        make_lesson("Програмування", lessonType::Lab, petrenko, 14, 3)
    };
    lesson tuesday[] = {
        make_lesson("Англійська мова", lessonType::Practice, kovalenko, 15, 2),
        make_lesson("Вища математика", lessonType::Practice, ivanenko, 15, 3)
    };
    lesson wednesday[] = {
        make_lesson("Фізика", lessonType::Lecture, ivanenko, 16, 1),
        make_lesson("Фізика", lessonType::Lab, ivanenko, 16, 2)
    };
    lesson friday[] = {
        make_lesson("Програмування", lessonType::Practice, petrenko, 18, 1),
        make_lesson("Англійська мова", lessonType::Practice, kovalenko, 18, 2)
    };
    lesson saturday = make_lesson("Історія мистецтв", lessonType::Elective_course, kovalenko, 19, 1);

    work_week week(51);
    week.set_day(WeekDayType::Monday, work_day(monday, 3, december(14)));
    week.set_day(WeekDayType::Tuesday, work_day(tuesday, 2, december(15)));
    week.set_day(WeekDayType::Wednesday, work_day(wednesday, 2, december(16)));
    week.set_day(WeekDayType::Thursday, work_day(december(17)));
    week.set_day(WeekDayType::Friday, work_day(friday, 2, december(18)));
    week.set_day(WeekDayType::Saturday, work_day(saturday, december(19)));

    cout << "=== Створений розклад ===\n" << week << "\n";

    if (!schedule_file::save(week, FILE_NAME)) {
        cout << "Не вдалося зберегти " << FILE_NAME << "\n";
        return 1;
    }
    cout << "Розклад збережено у " << FILE_NAME << "\n\n";

    schedule_file storage;   // має жити, поки використовується loaded_week
    work_week loaded_week;
    if (!storage.load(FILE_NAME, loaded_week)) {
        cout << "Не вдалося прочитати " << FILE_NAME << "\n";
        return 1;
    }
    cout << "=== Розклад, прочитаний з файлу ===\n" << loaded_week;
    return 0;
}
