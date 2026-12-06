#include <iomanip>
#include <iostream>
#include "Classes/schedule_file.h"
using namespace std;

#ifdef _WIN32
#include <windows.h>
#endif

void print_time(const DataTime &date) {
    DataTime::Time time = date.get_time();
    cout << setfill('0') << setw(2) << time.get_hour() << ":" << setw(2) << time.get_minute();
}

void print_week(const work_week &week) {
    const char *day_names[DAYS_IN_WORK_WEEK] = {
        "Понеділок", "Вівторок", "Середа", "Четвер", "П'ятниця", "Субота"
    };

    cout << "Тиждень №" << week.get_week_number() << "\n";
    const work_day *days = week.get_days();
    for (int i = 0; i < work_week::get_days_count(); i++) {
        cout << day_names[i] << ":";
        if (days[i].get_lessons_count() == 0) {
            cout << " пар немає\n";
            continue;
        }
        cout << "\n";
        const lesson *lessons = days[i].get_list_of_lessons();
        for (int j = 0; j < days[i].get_lessons_count(); j++) {
            cout << "  ";
            print_time(lessons[j].get_lesson_Start());
            cout << "-";
            print_time(lessons[j].get_lesson_End());
            char full_name[FULL_NAME_SIZE];
            lessons[j].get_professor().get_full_name(full_name, FULL_NAME_SIZE);
            cout << "  " << lessons[j].get_name_of_lesson() << " (" << full_name << ")\n";
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); // щоб кирилиця нормально виводилась у консоль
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
    print_week(loaded_week);
    return 0;
}
