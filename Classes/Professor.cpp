#include "Professor.h"
#include "binary_io.h"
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

bool Professor::is_same(const Professor &other) const {
    return strcmp(surname, other.surname) == 0 &&
           strcmp(name, other.name) == 0 &&
           strcmp(patronymic, other.patronymic) == 0;
}

void Professor::write(std::ostream &out) const {
    write_raw(out, surname);
    write_raw(out, name);
    write_raw(out, patronymic);
}

bool Professor::read(std::istream &in) {
    return read_text(in, surname) && read_text(in, name) && read_text(in, patronymic);
}

std::ostream &operator<<(std::ostream &out, const Professor &professor) {
    return out << professor.surname << " " << professor.name << " " << professor.patronymic;
}
