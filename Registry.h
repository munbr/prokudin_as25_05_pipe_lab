#pragma once
#include "Input.h"
#include <algorithm>
#include <climits>
#include <unordered_map>
#include <vector>

using Ids = std::vector<int>;

inline void report(const std::string& message) {
    std::cout << message << '\n';
    logEvent(message);
}

template<class T>
class Registry {
    std::unordered_map<int, T> objects;
public:
    bool contains(int id) const { return objects.count(id) != 0; }
    size_t size() const { return objects.size(); }
    bool empty() const { return objects.empty(); }

    bool insert(int id, T object) {
        return objects.emplace(id, std::move(object)).second;
    }

    void create(int& nextId) {
        if (nextId == INT_MAX) {
            report("Закончились доступные ID");
            return;
        }
        T object;
        object.create();
        insert(nextId, std::move(object));
        report("Создан объект ID " + std::to_string(nextId));
        ++nextId;
    }

    void edit() {
        if (empty()) {
            report("Нет объектов для редактирования");
            return;
        }
        int id = readNumber("ID для изменения", 1, INT_MAX);
        auto it = objects.find(id);
        if (it == objects.end()) {
            report("Объект не найден");
            return;
        }
        it->second.edit();
        logChange(id);
        report("Редактирование ID " + std::to_string(id) + " завершено");
    }

    void logChange(int id) const {
        std::ostringstream record;
        record << "Изменён ID " << id << ": ";
        objects.at(id).save(record);
        logEvent(record.str());
    }

    void remove(int id) {
        if (objects.erase(id)) report("Удалён ID " + std::to_string(id));
        else report("Объект не найден");
    }

    void remove() {
        if (empty()) {
            report("Нет объектов для удаления");
            return;
        }
        remove(readNumber("ID для удаления", 1, INT_MAX));
    }

    template<class Predicate>
    Ids find(Predicate matches) const {
        Ids result;
        for (const auto& [id, object] : objects)
            if (matches(object)) result.push_back(id);
        std::sort(result.begin(), result.end());
        return result;
    }

    Ids all() const {
        return find([](const T&) { return true; });
    }

    Ids byName() const {
        auto part = readLine("Название или его часть");
        return find([&](const T& object) {
            return object.getName().find(part) != std::string::npos;
        });
    }

    void show(const Ids& ids) const {
        report("Найдено объектов: " + std::to_string(ids.size()));
        for (int id : ids) {
            std::cout << "ID " << id << " | ";
            objects.at(id).show();
        }
    }

    T& at(int id) { return objects.at(id); }

    void save(std::ostream& out) const {
        out << size() << '\n';
        for (const auto& [id, object] : objects) {
            out << id << ' ';
            object.save(out);
            out << '\n';
        }
    }
};
