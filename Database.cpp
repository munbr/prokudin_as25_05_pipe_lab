#include "Database.h"
#include <filesystem>
#include <iomanip>

namespace fs = std::filesystem;

void Database::save() const {
    if (pipes.empty() && stations.empty()) {
        report("Нет данных для сохранения");
        return;
    }
    fs::path path = readLine("Имя файла для сохранения");
    std::error_code error;
    if (fs::equivalent(path, "actions.log", error) || fs::is_directory(path, error)) {
        report("Нельзя записать данные по этому пути");
        return;
    }
    fs::path temp = path;
    temp += ".tmp";
    if (fs::symlink_status(temp, error).type() != fs::file_type::not_found) {
        report("Временный путь занят или недоступен");
        return;
    }
    std::ofstream out(temp);
    if (!out) {
        report("Не удалось открыть файл для записи");
        return;
    }
    out << std::setprecision(17) << "PIPELAB2 " << nextId << '\n';
    stations.save(out);
    pipes.save(out);
    out.close();
    if (out) fs::rename(temp, path, error);
    if (!out || error) {
        fs::remove(temp, error);
        report("Ошибка сохранения");
        return;
    }
    report("Сохранение выполнено");
}

template<class T>
bool readGroup(std::istream& in, Registry<T>& registry, int nextId,
               const Registry<CS>* stations = nullptr) {
    int count;
    if (!(in >> count) || count < 0 || count >= nextId) return false;
    std::string line;
    std::getline(in, line);
    if (line.find_first_not_of(" \t\r") != std::string::npos) return false;
    for (int i = 0; i < count; ++i) {
        if (!std::getline(in, line)) return false;
        std::istringstream row(line);
        int id;
        T object;
        char extra;
        if (!(row >> id) || id < 1 || id >= nextId || (stations && stations->contains(id))
            || !object.load(row) || row >> extra || !registry.insert(id, std::move(object)))
            return false;
    }
    return true;
}

// В формате ЛР 1 сначала записана одна КС, затем одна труба.
bool Database::readLegacy(std::istream& in, int hasStation) {
    std::string name, stationClass;
    if (hasStation) {
        int total, active;
        if (!std::getline(in >> std::ws, name) || !(in >> total)
            || !std::getline(in >> std::ws, stationClass) || !(in >> active))
            return false;
        std::stringstream row;
        row << std::quoted(name) << ' ' << total << ' ' << std::quoted(stationClass)
            << ' ' << active;
        CS station;
        if (!station.load(row)) return false;
        stations.insert(nextId++, std::move(station));
    }
    bool hasPipe;
    if (!(in >> hasPipe)) return false;
    if (hasPipe) {
        if (!std::getline(in >> std::ws, name)) return false;
        std::string diameter, length, working;
        if (!(in >> diameter >> length >> working)) return false;
        std::stringstream row;
        row << std::quoted(name) << ' ' << diameter << ' ' << length << ' ' << working;
        Pipe pipe;
        char extra;
        if (!pipe.load(row) || row >> extra) return false;
        pipes.insert(nextId++, std::move(pipe));
    }
    return true;
}

bool Database::read(std::istream& in) {
    std::string version;
    if (!(in >> version)) return false;
    if (version == "PIPELAB2") {
        if (!(in >> nextId) || nextId < 1
            || !readGroup(in, stations, nextId)
            || !readGroup(in, pipes, nextId, &stations)) return false;
    } else if (version == "0" || version == "1") {
        if (!readLegacy(in, version == "1")) return false;
    } else return false;
    in >> std::ws;
    return in.eof() && !in.bad();
}

void Database::load() {
    std::ifstream in(readLine("Имя файла для загрузки"));
    if (!in) {
        report("Файл не открывается");
        return;
    }
    // Заменяем текущие данные только после проверки всего файла.
    Database loaded;
    if (!loaded.read(in)) {
        report("Файл повреждён. Текущие данные сохранены в памяти");
        return;
    }
    *this = std::move(loaded);
    report("Загружено труб: " + std::to_string(pipes.size())
           + ", КС: " + std::to_string(stations.size()));
}
