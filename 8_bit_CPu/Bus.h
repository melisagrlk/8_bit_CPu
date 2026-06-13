#pragma once
#include <cstdint>

class Bus {
private:
    uint8_t data;

public:
    Bus() : data(0x00) {}
    void write(uint8_t value) { data = value; }
    uint8_t read() const { return data; }
    void clear() { data = 0x00; }
};