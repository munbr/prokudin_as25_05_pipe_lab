#pragma once
#include <iosfwd>
#include <string>

class Pipe {
    std::string name;
    double length = 0;
    double diameter = 0;
    bool working = false;
public:
    void create();
    void edit();
    void setWorking(bool state);
    bool inRepair() const { return !working; }
    const std::string& getName() const { return name; }
    void show() const;
    void save(std::ostream& out) const;
    bool load(std::istream& in);
};
