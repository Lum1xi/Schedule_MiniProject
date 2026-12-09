#pragma once
#include <istream>
#include <ostream>
#define PROFESSOR_NAME_SIZE 50

class Professor {
    friend std::ostream &operator<<(std::ostream &out, const Professor &professor);

    char surname[PROFESSOR_NAME_SIZE]{};
    char name[PROFESSOR_NAME_SIZE]{};
    char patronymic[PROFESSOR_NAME_SIZE]{};
public:
    Professor();
    Professor(const char surname[], const char name[], const char patronymic[]);

    bool is_same(const Professor &other) const;

    void write(std::ostream &out) const;
    bool read(std::istream &in);
};
