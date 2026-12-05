#pragma once
#include <iosfwd>
#include <string>

class CS {
    std::string name;
    int total = 0;
    int active = 0;
    std::string stationClass;
public:
    void create();
    void edit();
    double idlePercent() const;
    const std::string& getName() const { return name; }
    void show() const;
    void save(std::ostream& out) const;
    bool load(std::istream& in);
};
