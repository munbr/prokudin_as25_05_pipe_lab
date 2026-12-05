#pragma once
#include "Pipe.h"
#include "CS.h"
#include "Registry.h"

class Database {
    int nextId = 1;
    bool read(std::istream& in);
    bool readLegacy(std::istream& in, int hasStation);
public:
    Registry<Pipe> pipes;
    Registry<CS> stations;
    void addPipe() { pipes.create(nextId); }
    void addStation() { stations.create(nextId); }
    void save() const;
    void load();
};
