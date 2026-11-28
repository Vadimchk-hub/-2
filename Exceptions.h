#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H
#include <exception>

// Класс исключения для некорректных оценок
class InvalidGradeException : public std::exception {
private:
    const char* message;
public:
    InvalidGradeException(const char* msg) : message(msg) {}
    const char* what() const noexcept override {
        return message;
    }
};
#endif
