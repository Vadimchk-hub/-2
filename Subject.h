#ifndef SUBJECT_H
#define SUBJECT_H
#include <iostream>

class SUBJECT {
private:
    char* name; // Название предмета
    int grade;  // Оценка
public:
    SUBJECT();
    SUBJECT(const char* n, int g);
    SUBJECT(const SUBJECT& other);
    ~SUBJECT();

    // Перегруженный оператор присваивания (глубокая копия)
    SUBJECT& operator=(const SUBJECT& other);

    void setName(const char* n);
    const char* getName() const;
    void setGrade(int g);
    int getGrade() const;
};
#endif
