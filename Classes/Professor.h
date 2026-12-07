#pragma once
#include <ostream>
#define PROFESSOR_NAME_SIZE 50

class Professor {
    friend class schedule_file;
    friend std::ostream &operator<<(std::ostream &out, const Professor &professor);

    char surname[PROFESSOR_NAME_SIZE]{};
    char name[PROFESSOR_NAME_SIZE]{};
    char patronymic[PROFESSOR_NAME_SIZE]{};
public:
    Professor();
    Professor(const char surname[], const char name[], const char patronymic[]);

    bool is_same(const char other_surname[], const char other_name[], const char other_patronymic[]) const;
};
