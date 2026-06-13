#pragma once
#include "ControlSignals.h"
#include "Bus.h"
#include "Register.h"
#include "ALU.h"
#include "RAM.h"

class CPU {
public:
    // Reusable Register instances matching your UML layout
    Register PC;
    Register MAR;
    Register IR;
    Register ACC;
    Register B_Reg;
    Register OUT_Reg;

    ALU alu;
    RAM ram;
    Bus commonBus;

    uint8_t T_State;
    bool Halted;
    ControlSignals sig;

    CPU();
    void HardReset();
    void Pulse();
};