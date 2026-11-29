#pragma once
#include "DataTime.h"
#include "lessonType.h"
#include "Professor.h"
#include <string>
#include <utility>
using namespace std;
class lesson {

    string name_of_lesson;
    lessonType lesson_type;
    Professor professor;
    DataTime lesson_Start;
    DataTime lesson_End;

public:
    lesson(string name_of_lesson, lessonType lesson_type, Professor professor, DataTime lesson_Start, DataTime lesson_End) :
    name_of_lesson(std::move(name_of_lesson)),
    lesson_type(lesson_type),
    professor(std::move(professor)),
    lesson_Start(lesson_Start),
    lesson_End(lesson_End)
    {}

    //сетери
    void set_name_of_lesson(const string& name) {
        name_of_lesson = name;
    }
    void set_lesson_type(lessonType new_type) {
        lesson_type = new_type;
    }
    void set_professor(const Professor& new_professor) {
        professor = new_professor;
    }
    void set_lesson_Start(const DataTime& new_start) {
        lesson_Start = new_start;
    }
    void set_lesson_End(const DataTime& new_end) {
        lesson_End = new_end;
    }
    //гетери

};