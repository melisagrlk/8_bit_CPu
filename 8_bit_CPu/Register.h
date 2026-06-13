#pragma once
#include <cstdint>
#include <string>

using namespace std;

class Register {
private:
    uint8_t value;
    string name;

public:
    Register(string regName);
    void load(uint8_t busValue);
    uint8_t enable() const;
    uint8_t getValue() const;
    void reset();
};