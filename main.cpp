#include <iostream>
#include "Classes/schedule_file.h"
using namespace std;

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    Professor ivanenko("Іваненко", "Іван", "Іванович");
    Professor petrenko("Петренко", "Петро", "Петрович");

    lesson monday_lessons[] = {
        lesson("Вища математика", lessonType::Lecture, ivanenko,
               DataTime(14, MonthType::December, 2026, DataTime::Time(8, 30)),
               DataTime(14, MonthType::December, 2026, DataTime::Time(9, 50))),
        lesson("Програмування", lessonType::Lab, petrenko,
               DataTime(14, MonthType::December, 2026, DataTime::Time(10, 5)),
               DataTime(14, MonthType::December, 2026, DataTime::Time(11, 25)))
    };
    lesson saturday_lesson("Фізкультура", lessonType::Practice, ivanenko,
                           DataTime(19, MonthType::December, 2026, DataTime::Time(9, 0)),
                           DataTime(19, MonthType::December, 2026, DataTime::Time(10, 20)));

    work_week week(50);
    week.set_day(WeekDayType::Monday, work_day(monday_lessons, 2, DataTime(14, MonthType::December, 2026)));
    week.set_day(WeekDayType::Saturday, work_day(saturday_lesson, DataTime(19, MonthType::December, 2026)));

    if (!schedule_file::save(week, "schedule.bin")) {
        cout << "Не вдалося зберегти schedule.bin\n";
        return 1;
    }
    cout << "Розклад збережено у schedule.bin\n\n";

    schedule_file storage;   // має жити, поки використовується loaded_week
    work_week loaded_week;
    if (!storage.load("schedule.bin", loaded_week)) {
        cout << "Не вдалося прочитати schedule.bin\n";
        return 1;
    }
    cout << loaded_week;
    return 0;
}
