#include "lesson.h"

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

std::ostream &operator<<(std::ostream &out, const lesson &item) {
    return out << item.lesson_Start.time << "-" << item.lesson_End.time << "  "
               << item.name_of_lesson << " (" << *item.professor << ")";
}
