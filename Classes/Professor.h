#pragma once
#include <string>
using namespace std;
class Professor {
    string surname;
    string name;
    string patronymic;
public:
    Professor(string surname, string name, string patronymic) :
    surname(std::move(surname)),
    name(std::move(name)),
    patronymic(std::move(patronymic))
    {}

    string get_full_name() const {
        return surname + " " + name + " " + patronymic;
    }
};