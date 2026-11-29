#include "FileUtils.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>
#include <cctype>
#include <stdexcept>

// Проверка наличия двузначного числа в строке
bool hasTwoDigitNumber(const char* str) {
    int len = strlen(str);
    for (int i = 0; i < len; ++i) {
        if (isdigit((unsigned char)str[i])) {
            // Проверяем, что это начало числа (предыдущий символ не цифра)
            bool prevIsDigit = (i > 0 && isdigit((unsigned char)str[i-1]));
            // Проверяем, что следующая цифра есть (для двузначности)
            bool nextIsDigit = (i + 1 < len && isdigit((unsigned char)str[i+1]));
            // Проверяем, что после второй цифры нет третьей (чтобы не было трехзначных)
            bool nextNextIsDigit = (i + 2 < len && isdigit((unsigned char)str[i+2]));

            if (!prevIsDigit && nextIsDigit && !nextNextIsDigit) return true;
        }
    }
    return false;
}

void processFileTask2(const char* filename) {
    std::ifstream file(filename);
    if (!file.is_open()) throw std::runtime_error("Failed to open file!");

    std::stringstream buffer;
    buffer << file.rdbuf(); // Чтение всего файла в поток
    file.close();

    char line[1024];
    bool found = false;
    std::cout << "\n--- Lines containing two-digit numbers ---\n";

    while (buffer.getline(line, 1024)) {
        if (hasTwoDigitNumber(line)) {
            std::cout << line << "\n";
            found = true;
        }
    }
    if (!found) std::cout << "No lines with two-digit numbers found.\n";
}
