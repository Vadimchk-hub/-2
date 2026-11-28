#include "Subject.h"
#include <cstring>

SUBJECT::SUBJECT() : name(nullptr), grade(0) {
    std::cout << "[SUBJECT] Default constructor called\n";
}

SUBJECT::SUBJECT(const char* n, int g) : grade(g) {
    std::cout << "[SUBJECT] Parameterized constructor for " << n << "\n";
    name = new char[strlen(n) + 1];
    strcpy(name, n);
}

SUBJECT::SUBJECT(const SUBJECT& other) : grade(other.grade) {
    std::cout << "[SUBJECT] Copy constructor for " << other.name << "\n";
    if (other.name) {
        name = new char[strlen(other.name) + 1];
        strcpy(name, other.name);
    } else name = nullptr;
}

SUBJECT::~SUBJECT() {
    std::cout << "[SUBJECT] Destructor for " << (name ? name : "null") << "\n";
    delete[] name;
}

// Глубокое присваивание: освобождаем старую память, выделяем новую, копируем строку
SUBJECT& SUBJECT::operator=(const SUBJECT& other) {
    std::cout << "[SUBJECT] Assignment operator called\n";
    if (this == &other) return *this; // защита от самоприсваивания
    delete[] name;
    if (other.name) {
        name = new char[strlen(other.name) + 1];
        strcpy(name, other.name);
    } else name = nullptr;
    grade = other.grade;
    return *this;
}

void SUBJECT::setName(const char* n) {
    delete[] name;
    name = new char[strlen(n) + 1];
    strcpy(name, n);
}

const char* SUBJECT::getName() const { return name; }
void SUBJECT::setGrade(int g) { grade = g; }
int SUBJECT::getGrade() const { return grade; }
