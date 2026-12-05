#include "CS.h"
#include "Input.h"
#include <climits>
#include <iomanip>

void CS::create() {
    name = readLine("Название КС");
    total = readNumber("Всего цехов", 1, INT_MAX);
    active = readNumber("Работающих цехов", 0, total);
    stationClass = readLine("Класс КС");
}

void CS::edit() {
    while (true) {
        switch (readNumber("1 — работающие цеха, 2 — название, 3 — всего цехов, 4 — класс КС, 0 — назад", 0, 4)) {
            case 1: active = readNumber("Работающих цехов", 0, total); break;
            case 2: name = readLine("Новое название"); break;
            case 3: {
                int newTotal = readNumber("Всего цехов", 1, INT_MAX);
                int newActive = readNumber("Работающих цехов", 0, newTotal);
                total = newTotal;
                active = newActive;
                break;
            }
            case 4: stationClass = readLine("Новый класс КС"); break;
            case 0: return;
        }
    }
}

double CS::idlePercent() const {
    return 100.0 * (total - active) / total;
}

void CS::show() const {
    std::cout << "КС " << name << ", класс " << stationClass
              << ", работают " << active << '/' << total
              << ", незадействовано " << idlePercent() << "%\n";
}

void CS::save(std::ostream& out) const {
    out << std::quoted(name) << ' ' << total << ' '
        << std::quoted(stationClass) << ' ' << active;
}

bool CS::load(std::istream& in) {
    return in >> std::quoted(name) >> total >> std::quoted(stationClass) >> active
        && total > 0 && active >= 0 && active <= total
        && name.find_first_not_of(" \t\r") != std::string::npos
        && stationClass.find_first_not_of(" \t\r") != std::string::npos;
}
