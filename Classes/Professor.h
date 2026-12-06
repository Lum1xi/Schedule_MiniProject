#pragma once
#define PROFESSOR_NAME_SIZE 50
// прізвище + ім'я + по батькові з пробілами між ними
#define FULL_NAME_SIZE (3 * PROFESSOR_NAME_SIZE)

class Professor {
    char surname[PROFESSOR_NAME_SIZE]{};
    char name[PROFESSOR_NAME_SIZE]{};
    char patronymic[PROFESSOR_NAME_SIZE]{};
public:
    // порожній викладач (потрібен, щоб можна було створити масив викладачів)
    Professor();
    Professor(const char surname[], const char name[], const char patronymic[]);

    //гетери
    const char *get_surname() const;
    const char *get_name() const;
    const char *get_patronymic() const;
    // записує "Прізвище Ім'я По-батькові" у масив result розміром result_size
    void get_full_name(char result[], int result_size) const;
    // чи це той самий викладач (однакові ПІБ)
    bool is_same(const char other_surname[], const char other_name[], const char other_patronymic[]) const;
};
