#include "Database.h"
#include <set>
#include <cctype>

Ids selectPipes(const Registry<Pipe>& pipes) {
    int mode = readNumber("1 — все трубы, 2 — по названию, 3 — по состоянию", 1, 3);
    if (mode == 1) return pipes.all();
    if (mode == 2) return pipes.byName();
    bool repair = readNumber("0 — в ремонте, 1 — в работе", 0, 1) == 0;
    return pipes.find([repair](const Pipe& pipe) { return pipe.inRepair() == repair; });
}

Ids selectStations(const Registry<CS>& stations) {
    int mode = readNumber("1 — по названию, 2 — по проценту незадействованных цехов", 1, 2);
    if (mode == 1) return stations.byName();
    double low = readNumber<double>("Минимальный процент", 0, 100);
    double high = readNumber<double>("Максимальный процент", low, 100);
    return stations.find([low, high](const CS& station) {
        double percent = station.idlePercent();
        return low <= percent && percent <= high;
    });
}

Ids chooseSubset(const Ids& found) {
    while (true) {
        std::istringstream input(readLine("ID через пробел, 0 — отмена"));
        std::set<int> selected;
        int id;
        bool valid = true;
        while (input >> std::ws && !input.eof()) {
            if (!(input >> id)) {
                valid = false;
                break;
            }
            if (id == 0 && selected.empty() && input.eof()) return {};
            if (!input.eof() && !std::isspace(input.peek())) {
                valid = false;
                break;
            }
            if (!std::binary_search(found.begin(), found.end(), id)) {
                valid = false;
                break;
            }
            selected.insert(id);
        }
        if (valid && !selected.empty()) return Ids(selected.begin(), selected.end());
        report("Укажите только ID из результатов поиска");
    }
}

void batch(Registry<Pipe>& pipes) {
    if (pipes.empty()) {
        report("Нет созданных труб для поиска");
        return;
    }
    Ids ids = selectPipes(pipes);
    pipes.show(ids);
    if (ids.empty()) return;
    int scope = readNumber("0 — назад, 1 — все найденные, 2 — выбрать ID", 0, 2);
    if (scope == 0) return;
    if (scope == 2) ids = chooseSubset(ids);
    if (ids.empty()) return;
    int action = readNumber("0 — отмена, 1 — сменить состояние, 2 — удалить", 0, 2);
    if (action == 1) {
        bool working = readNumber("Новое состояние: 0 — в ремонте, 1 — в работе", 0, 1);
        for (int id : ids) {
            pipes.at(id).setWorking(working);
            pipes.logChange(id);
        }
        report("Обработано труб: " + std::to_string(ids.size()));
    } else if (action == 2) {
        for (int id : ids) pipes.remove(id);
    }
}

void run() {
    Database db;
    const std::string menu =
        "\n========== Главное меню ==========\n"
        "1  — Добавить трубу\n"
        "2  — Изменить трубу\n"
        "3  — Добавить КС\n"
        "4  — Изменить КС\n"
        "5  — Показать все объекты\n"
        "6  — Сохранить\n"
        "7  — Загрузить\n"
        "8  — Удалить трубу\n"
        "9  — Удалить КС\n"
        "10 — Поиск и пакетные операции с трубами\n"
        "11 — Найти КС\n"
        "0  — Выход\n"
        "==================================\n"
        "Выберите команду";
    while (true) {
        switch (readNumber(menu, 0, 11)) {
            case 1: db.addPipe(); break;
            case 2: db.pipes.edit(); break;
            case 3: db.addStation(); break;
            case 4: db.stations.edit(); break;
            case 5:
                if (db.pipes.empty()) report("Трубы ещё не созданы");
                else db.pipes.show(db.pipes.all());
                if (db.stations.empty()) report("КС ещё не созданы");
                else db.stations.show(db.stations.all());
                break;
            case 6: db.save(); break;
            case 7: db.load(); break;
            case 8: db.pipes.remove(); break;
            case 9: db.stations.remove(); break;
            case 10: batch(db.pipes); break;
            case 11:
                if (db.stations.empty()) report("Нет созданных КС для поиска");
                else db.stations.show(selectStations(db.stations));
                break;
            case 0: return;
        }
    }
}

int main() {
    journal.open("actions.log", std::ios::app);
    try {
        logEvent("--- Запуск программы ---");
        run();
        logEvent("--- Выход ---");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

