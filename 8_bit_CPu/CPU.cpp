#include "CPU.h"

CPU::CPU() : PC("PC"), MAR("MAR"), IR("IR"), ACC("ACC"), B_Reg("B_Reg"), OUT_Reg("OUT_Reg") {
    HardReset();
}

void CPU::HardReset() {
    PC.reset();
    MAR.reset();
    IR.reset();
    ACC.reset();
    B_Reg.reset();
    OUT_Reg.reset();
    alu.reset();
    ram.reset();
    commonBus.clear();

    T_State = 1;
    Halted = false;
    sig = { false, false, false, false, false, false, false, false, false, false, false, false };

    // Academic Test Program (250 + 10 = 260 -> Overflow yields OUT = 4)
    ram.writeDirect(0, 0x09); // LDA 9
    ram.writeDirect(1, 0x1A); // ADD 10
    ram.writeDirect(2, 0xE0); // OUT
    ram.writeDirect(3, 0xF0); // HLT
    ram.writeDirect(9, 250);
    ram.writeDirect(10, 10);
}

void CPU::Pulse() {
    if (Halted) return;

    commonBus.clear();
    sig = { false, false, false, false, false, false, false, false, false, false, false, false };

    // 1. FETCH PHASE (T1 - T3 are identical for all instructions)
    if (T_State == 1) {
        sig.Ep = true;
        sig.Lm = true;
    }
    else if (T_State == 2) {
        sig.Cp = true;
    }
    else if (T_State == 3) {
        sig.Ce = true;
        sig.Li = true;
    }
    // 2. EXECUTE PHASE (T4 - T6 depends on Opcode)
    else {
        uint8_t opcode = (IR.getValue() >> 4) & 0x0F;

        if (opcode == 0x00) { // LDA
            if (T_State == 4) { sig.Ei = true; sig.Lm = true; }
            else if (T_State == 5) { sig.Ce = true; sig.La = true; }
        }
        else if (opcode == 0x01 || opcode == 0x02) { // ADD
            if (T_State == 4) { sig.Ei = true; sig.Lm = true; }
            else if (T_State == 5) { sig.Ce = true; sig.Lb = true; }
            else if (T_State == 6) { sig.Eu = true; sig.La = true; }
        }
        else if (opcode == 0x0E) { // OUT
            if (T_State == 4) { sig.Ea = true; sig.Lo = true; }
        }
        else if (opcode == 0x0F) { // HLT
            if (T_State == 4) { Halted = true; }
        }
    }

    // Write active module data to the Common Bus
    if (sig.Ep) commonBus.write(PC.enable());
    if (sig.Ce) commonBus.write(ram.read(MAR.getValue()));
    if (sig.Ei) commonBus.write(IR.getValue() & 0x0F);
    if (sig.Ea) commonBus.write(ACC.enable());

    // Evaluate ALU dynamically based on current Accumulator and B Register values
    // Note: Pass sig.Eu to latch flags only when ALU out is explicitly required
    alu.update(ACC.getValue(), B_Reg.getValue(), sig.Su, sig.Eu);
    if (sig.Eu) commonBus.write(alu.enable());

    // Modules read data from the Common Bus based on Load signals
    if (sig.Lm) MAR.load(commonBus.read());
    if (sig.Li) IR.load(commonBus.read());
    if (sig.La) ACC.load(commonBus.read());
    if (sig.Lb) B_Reg.load(commonBus.read());
    if (sig.Lo) OUT_Reg.load(commonBus.read());

    // Internal status updates
    if (sig.Cp) PC.load(PC.getValue() + 1);

    T_State++;
    if (T_State > 6) T_State = 1;
}