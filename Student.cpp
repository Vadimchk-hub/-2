#include "Student.h"
#include "Exceptions.h"
#include <cstring>
#include <limits>

STUDENT::STUDENT() : PERSON(), groupNumber(0), subjects(nullptr), subjectCount(0) {
    std::cout << "[STUDENT] Default constructor called\n";
}

STUDENT::STUDENT(const char* name, int group, const SUBJECT* subs, int count)
    : PERSON(name), groupNumber(group), subjectCount(count) {
    std::cout << "[STUDENT] Parameterized constructor for " << name << "\n";
    if (count > 0 && subs) {
        subjects = new SUBJECT[count];
        for (int i = 0; i < count; ++i) subjects[i] = subs[i];
    } else subjects = nullptr;
}

STUDENT::STUDENT(const STUDENT& other)
    : PERSON(other), groupNumber(other.groupNumber), subjectCount(other.subjectCount) {
    std::cout << "[STUDENT] Copy constructor for " << fullName << "\n";
    if (subjectCount > 0 && other.subjects) {
        subjects = new SUBJECT[subjectCount];
        for (int i = 0; i < subjectCount; ++i) subjects[i] = other.subjects[i];
    } else subjects = nullptr;
}

STUDENT::~STUDENT() {
    std::cout << "[STUDENT] Destructor for " << (fullName ? fullName : "null") << "\n";
    delete[] subjects;
}

// Глубокое присваивание для STUDENT
STUDENT& STUDENT::operator=(const STUDENT& other) {
    std::cout << "[STUDENT] Assignment operator called\n";
    if (this == &other) return *this;
    PERSON::operator=(other); // копируем ФИО через оператор базового класса
    groupNumber = other.groupNumber;
    delete[] subjects;        // освобождаем старый массив
    subjectCount = other.subjectCount;
    if (subjectCount > 0 && other.subjects) {
        subjects = new SUBJECT[subjectCount];
        for (int i = 0; i < subjectCount; ++i)
            subjects[i] = other.subjects[i]; // теперь это ГЛУБОКОЕ присваивание
    } else subjects = nullptr;
    return *this;
}

void STUDENT::setGroupNumber(int group) { groupNumber = group; }
int STUDENT::getGroupNumber() const { return groupNumber; }

void STUDENT::setSubjects(const SUBJECT* subs, int count) {
    delete[] subjects;
    subjectCount = count;
    if (count > 0 && subs) {
        subjects = new SUBJECT[count];
        for (int i = 0; i < count; ++i) subjects[i] = subs[i];
    } else subjects = nullptr;
}

const SUBJECT* STUDENT::getSubjects() const { return subjects; }
int STUDENT::getSubjectCount() const { return subjectCount; }

double STUDENT::getAverageGrade() const {
    if (subjectCount == 0) return 0;
    double sum = 0;
    for (int i = 0; i < subjectCount; ++i) sum += subjects[i].getGrade();
    return sum / subjectCount;
}

bool STUDENT::hasGradeTwo() const {
    for (int i = 0; i < subjectCount; ++i) {
        if (subjects[i].getGrade() == 2) return true;
    }
    return false;
}

// Вывод студента на экран
std::ostream& operator<<(std::ostream& os, const STUDENT& s) {
    os << "Name: " << s.fullName << " | Group: " << s.groupNumber
       << " | Avg Grade: " << s.getAverageGrade() << "\n";
    for (int i = 0; i < s.subjectCount; ++i) {
        os << "  - Subject: " << s.subjects[i].getName()
           << ", Grade: " << s.subjects[i].getGrade() << "\n";
    }
    return os;
}

// Ввод студента с клавиатуры
std::istream& operator>>(std::istream& is, STUDENT& s) {
    char buffer[256];

    std::cout << "Enter Full Name: ";
    is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    is.getline(buffer, 256);
    s.setFullName(buffer);

    std::cout << "Enter Group Number: ";
    is >> s.groupNumber;

    std::cout << "Enter number of subjects: ";
    int count;
    is >> count;
    if (count < 0) throw std::invalid_argument("Number of subjects cannot be negative");

    SUBJECT* subs = new SUBJECT[count];
    for (int i = 0; i < count; ++i) {
        char subjName[256];
        std::cout << "Subject " << i + 1 << " name: ";
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        is.getline(subjName, 256);

        int grade;
        std::cout << "Grade for this subject (2-5): ";
        is >> grade;

        if (grade < 2 || grade > 5) {
            delete[] subs;
            throw InvalidGradeException("Error: Grade must be between 2 and 5!");
        }

        subs[i].setName(subjName);
        subs[i].setGrade(grade);
    }

    s.setSubjects(subs, count);
    delete[] subs; // Освобождаем временный массив, так как setSubjects создает копию
    return is;
}
