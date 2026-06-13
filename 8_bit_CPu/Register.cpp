#include "Register.h"

Register::Register(string regName) : name(regName), value(0x00) {}

void Register::load(uint8_t busValue) {
    value = busValue;
}

uint8_t Register::enable() const {
    return value;
}

uint8_t Register::getValue() const {
    return value;
}

void Register::reset() {
    value = 0x00;
}