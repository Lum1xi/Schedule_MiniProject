#include "lesson.h"

// "порожній" викладач для пари, створеної без параметрів,
// щоб get_professor() завжди повертав справжній об'єкт
static Professor no_professor;

lesson::lesson() :
    lesson_type(lessonType::Lecture),
    professor(&no_professor),
    lesson_Start(0, MonthType::January, 0),
    lesson_End(0, MonthType::January, 0)
{}

lesson::lesson(const char name_of_lesson[], lessonType lesson_type, Professor &professor,
               const DataTime &lesson_Start, const DataTime &lesson_End) :
    lesson_type(lesson_type),
    professor(&professor),
    lesson_Start(lesson_Start),
    lesson_End(lesson_End)
{
    set_name_of_lesson(name_of_lesson);
}

//сетери
void lesson::set_name_of_lesson(const char new_name[]) {
    int i = 0;
    if (new_name != nullptr) {
        while (new_name[i] != '\0' && i < LIST_SIZE - 1) {
            name_of_lesson[i] = new_name[i];
            i++;
        }
    }
    name_of_lesson[i] = '\0';
}

void lesson::set_lesson_type(lessonType new_type) {
    lesson_type = new_type;
}

void lesson::set_professor(Professor &new_professor) {
    professor = &new_professor;
}

void lesson::set_lesson_Start(const DataTime &new_start) {
    lesson_Start = new_start;
}

void lesson::set_lesson_End(const DataTime &new_end) {
    lesson_End = new_end;
}

//гетери
const char *lesson::get_name_of_lesson() const {
    return name_of_lesson;
}

lessonType lesson::get_lesson_type() const {
    return lesson_type;
}

const Professor &lesson::get_professor() const {
    return *professor;
}

DataTime lesson::get_lesson_Start() const {
    return lesson_Start;
}

DataTime lesson::get_lesson_End() const {
    return lesson_End;
}
