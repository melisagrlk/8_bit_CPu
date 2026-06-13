#pragma once
#include <cstdint>

class ALU {
private:
    uint8_t result;
    bool carryFlag;
    bool zeroFlag;

public:
    ALU() : result(0x00), carryFlag(false), zeroFlag(false) {}

    void update(uint8_t regA, uint8_t regB, bool suSignal, bool isALUActive) {
        if (!suSignal) {
            uint16_t tempResult = static_cast<uint16_t>(regA) + static_cast<uint16_t>(regB);
            result = static_cast<uint8_t>(tempResult & 0xFF);

            // Flags are only latched when the Eu (ALU Enable) signal is actively high
            if (isALUActive) {
                carryFlag = (tempResult > 0xFF);
                zeroFlag = (result == 0x00);
            }
        }
        else {
            result = regA - regB;
            if (isALUActive) {
                carryFlag = (regA >= regB);
                zeroFlag = (result == 0x00);
            }
        }
    }

    uint8_t enable() const { return result; }
    uint8_t getResult() const { return result; }
    bool getCarryFlag() const { return carryFlag; }
    bool getZeroFlag() const { return zeroFlag; }

    void reset() {
        result = 0x00;
        carryFlag = false;
        zeroFlag = false;
    }
};