#pragma once
#include <ctime>
#include <iomanip>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

inline std::ofstream journal;

inline void logEvent(const std::string& message) {
    auto now = std::time(nullptr);
    journal << std::put_time(std::localtime(&now), "%F %T ") << message << std::endl;
    if (!journal) throw std::runtime_error("Ошибка записи журнала");
}

inline std::string readLine(const std::string& prompt) {
    while (true) {
        std::cout << prompt << ": " << std::flush;
        std::string line;
        if (!std::getline(std::cin, line)) {
            logEvent("Конец ввода");
            throw std::runtime_error("Ввод завершён");
        }
        const auto lastLine = prompt.find_last_of('\n');
        logEvent(prompt.substr(lastLine == std::string::npos ? 0 : lastLine + 1) + " -> " + line);
        auto first = line.find_first_not_of(" \t\r");
        if (first != std::string::npos)
            return line.substr(first, line.find_last_not_of(" \t\r") - first + 1);
        std::cout << "Пустое значение.\n";
    }
}

template<class T>
T readNumber(const std::string& prompt, T low, T high) {
    while (true) {
        std::istringstream input(readLine(prompt));
        T value;
        char extra;
        if (input >> value && !(input >> extra) && std::isfinite(value)
            && value >= low && value <= high)
            return value;
        std::cout << "Введите число от " << low << " до " << high << ".\n";
        logEvent("Некорректное число");
    }
}
