#pragma once
#include "DataTime.h"
#include "lessonType.h"
#include "Professor.h"
#define LIST_SIZE 100
class lesson {
    friend std::ostream &operator<<(std::ostream &out, const lesson &item);

    char name_of_lesson[LIST_SIZE]{};
    lessonType lesson_type;
    Professor *professor;
    DataTime lesson_Start;
    DataTime lesson_End;

public:
    lesson();
    lesson(const char name_of_lesson[], lessonType lesson_type, Professor &professor,
          const DataTime &lesson_Start, const DataTime &lesson_End);

    void set_name_of_lesson(const char new_name[]);
    void set_lesson_type(lessonType new_type);
    void set_professor(Professor &new_professor);
    void set_lesson_Start(const DataTime &new_start);
    void set_lesson_End(const DataTime &new_end);

    void write(std::ostream &out) const;
    bool read(std::istream &in, Professor &file_professor);
};
