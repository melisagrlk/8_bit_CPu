#pragma once
#include <cstdint>

class RAM {
private:
    uint8_t memory[16];

public:
    RAM() { reset(); }

    void reset() {
        for (int i = 0; i < 16; i++) memory[i] = 0x00;
    }

    uint8_t read(uint8_t address) const {
        return memory[address & 0x0F];
    }

    void writeDirect(uint8_t address, uint8_t value) {
        memory[address & 0x0F] = value;
    }

    const uint8_t* getMemoryRaw() const {
        return memory;
    }
};