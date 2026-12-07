#include "Professor.h"
#include <cstring>

static void copy_text(char destination[], int destination_size, const char source[]) {
    if (source == nullptr) {
        destination[0] = '\0';
        return;
    }
    strncpy(destination, source, destination_size - 1);
    destination[destination_size - 1] = '\0';
}

Professor::Professor() {
}

Professor::Professor(const char surname[], const char name[], const char patronymic[]) {
    copy_text(this->surname, PROFESSOR_NAME_SIZE, surname);
    copy_text(this->name, PROFESSOR_NAME_SIZE, name);
    copy_text(this->patronymic, PROFESSOR_NAME_SIZE, patronymic);
}

bool Professor::is_same(const char other_surname[], const char other_name[], const char other_patronymic[]) const {
    return strcmp(surname, other_surname) == 0 &&
           strcmp(name, other_name) == 0 &&
           strcmp(patronymic, other_patronymic) == 0;
}

std::ostream &operator<<(std::ostream &out, const Professor &professor) {
    return out << professor.surname << " " << professor.name << " " << professor.patronymic;
}
