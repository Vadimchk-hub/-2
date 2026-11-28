#include "Person.h"
#include <iostream>
#include <cstring>

PERSON::PERSON() : fullName(nullptr) {
    std::cout << "[PERSON] Default constructor called\n";
}

PERSON::PERSON(const char* name) {
    std::cout << "[PERSON] Parameterized constructor for " << name << "\n";
    fullName = new char[strlen(name) + 1];
    strcpy(fullName, name);
}

PERSON::PERSON(const PERSON& other) {
    std::cout << "[PERSON] Copy constructor for " << other.fullName << "\n";
    if (other.fullName) {
        fullName = new char[strlen(other.fullName) + 1];
        strcpy(fullName, other.fullName);
    } else fullName = nullptr;
}

PERSON::~PERSON() {
    std::cout << "[PERSON] Destructor for " << (fullName ? fullName : "null") << "\n";
    delete[] fullName;
}

// Глубокое присваивание
PERSON& PERSON::operator=(const PERSON& other) {
    std::cout << "[PERSON] Assignment operator called\n";
    if (this == &other) return *this;
    delete[] fullName;
    if (other.fullName) {
        fullName = new char[strlen(other.fullName) + 1];
        strcpy(fullName, other.fullName);
    } else fullName = nullptr;
    return *this;
}

void PERSON::setFullName(const char* name) {
    delete[] fullName;
    fullName = new char[strlen(name) + 1];
    strcpy(fullName, name);
}

const char* PERSON::getFullName() const { return fullName; }
