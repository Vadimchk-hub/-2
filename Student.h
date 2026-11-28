#ifndef STUDENT_H
#define STUDENT_H
#include "Person.h"
#include "Subject.h"
#include <iostream>

class STUDENT : public PERSON {
private:
    int groupNumber;      // Номер группы
    SUBJECT* subjects;    // Массив предметов
    int subjectCount;     // Количество предметов
public:
    STUDENT();
    STUDENT(const char* name, int group, const SUBJECT* subs, int count);
    STUDENT(const STUDENT& other);
    ~STUDENT();

    // Перегруженный оператор присваивания (глубокая копия)
    STUDENT& operator=(const STUDENT& other);

    void setGroupNumber(int group);
    int getGroupNumber() const;
    void setSubjects(const SUBJECT* subs, int count);
    const SUBJECT* getSubjects() const;
    int getSubjectCount() const;

    double getAverageGrade() const;
    bool hasGradeTwo() const;

    // Перегрузка операторов ввода/вывода
    friend std::ostream& operator<<(std::ostream& os, const STUDENT& s);
    friend std::istream& operator>>(std::istream& is, STUDENT& s);
};
#endif
