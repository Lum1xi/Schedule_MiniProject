#pragma once
#include "DataTime.h"
#include "lessonType.h"
#include "Professor.h"
#define LIST_SIZE 100
class lesson {
    char name_of_lesson[LIST_SIZE]{};
    lessonType lesson_type;
    // вказівник, а не посилання: так set_professor міняє викладача саме цієї пари,
    // а не перезаписує об'єкт викладача, спільний для багатьох пар
    Professor *professor;
    DataTime lesson_Start;
    DataTime lesson_End;

public:
    // порожня пара (потрібна, щоб можна було створити масив пар)
    lesson();
    lesson(const char name_of_lesson[], lessonType lesson_type, Professor &professor,
          const DataTime &lesson_Start, const DataTime &lesson_End);

    //сетери
    void set_name_of_lesson(const char new_name[]);
    void set_lesson_type(lessonType new_type);
    void set_professor(Professor &new_professor);
    void set_lesson_Start(const DataTime &new_start);
    void set_lesson_End(const DataTime &new_end);

    //гетери
    const char *get_name_of_lesson() const;
    lessonType get_lesson_type() const;
    const Professor &get_professor() const;
    DataTime get_lesson_Start() const;
    DataTime get_lesson_End() const;
};
