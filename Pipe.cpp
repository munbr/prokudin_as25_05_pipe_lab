#include "Pipe.h"
#include "Input.h"
#include <iomanip>
#include <climits>

void Pipe::create() {
    name = readLine("Название трубы");
    length = readNumber<double>("Длина", 1, INT_MAX);
    diameter = readNumber<double>("Диаметр", 1, INT_MAX);
    setWorking(readNumber("0 — в ремонте, 1 — в работе", 0, 1));
}

void Pipe::edit() {
    while (true) {
        switch (readNumber("1 — состояние, 2 — название, 3 — длина, 4 — диаметр, 0 — назад", 0, 4)) {
            case 1: setWorking(readNumber("0 — в ремонте, 1 — в работе", 0, 1)); break;
            case 2: name = readLine("Новое название"); break;
            case 3: length = readNumber<double>("Новая длина", 1, INT_MAX); break;
            case 4: diameter = readNumber<double>("Новый диаметр", 1, INT_MAX); break;
            case 0: return;
        }
    }
}

void Pipe::setWorking(bool state) {
    working = state;
}

void Pipe::show() const {
    std::cout << "Труба " << name << ", длина " << length
              << ", диаметр " << diameter
              << (working ? ", в работе\n" : ", в ремонте\n");
}

void Pipe::save(std::ostream& out) const {
    out << std::quoted(name) << ' ' << diameter << ' ' << length << ' ' << working;
}

bool Pipe::load(std::istream& in) {
    return in >> std::quoted(name) >> diameter >> length >> working
        && name.find_first_not_of(" \t\r") != std::string::npos
        && diameter >= 1 && diameter <= INT_MAX && length >= 1 && length <= INT_MAX;
}
