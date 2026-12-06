#pragma once
#include "DataTime.h"
#include "lessonType.h"
#include "Professor.h"
#include <string>
#define LIST_SIZE 100
using namespace std;
class lesson {
    char name_of_lesson[LIST_SIZE]{};
    lessonType lesson_type;
    Professor &professor;
    DataTime lesson_Start;
    DataTime lesson_End;

public:
    lesson(const char name_of_lesson[], lessonType lesson_type, Professor &professor,
          const DataTime &lesson_Start, const DataTime &lesson_End) :
       lesson_type(lesson_type),
       professor(professor),
       lesson_Start(lesson_Start),
       lesson_End(lesson_End)
    {
        set_name_of_lesson(name_of_lesson);
    }

    //сетери
    void set_name_of_lesson(const char new_name[]) {
        int i = 0;
        while (new_name[i] != '\0' && i < 99) {
            name_of_lesson[i] = new_name[i];
            i++;
        }
        name_of_lesson[i] = '\0';
    }
    void set_lesson_type(lessonType new_type) {
        lesson_type = new_type;
    }
    void set_professor(const Professor& new_professor) const {
        professor = new_professor;
    }
    void set_lesson_Start(const DataTime& new_start) {
        lesson_Start = new_start;
    }
    void set_lesson_End(const DataTime& new_end) {
        lesson_End = new_end;
    }
    // //гетери
    // DataTime get_lesson_Times() const {
    //     DataTime to_return[2] = {this->lesson_Start, this->lesson_End};
    //     return *to_return;
    // }
    //
};