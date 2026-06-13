#include <windows.h>
#include <string>
#include <sstream>
#include <cstdint>
#include "CPU.h"

using namespace std;

// Main Hardware orchestrator instance built upon your modular UML blueprint
CPU core;

HWND hStatus, hRegisters, hFlags, hRamText;

void UpdateUI() {
    wstring statusStr = L"TIME STEP: T-" + to_wstring(core.T_State);
    if (core.Halted) statusStr += L" | STATUS: HALTED (HLT)";
    else statusStr += L" | STATUS: RUNNING";
    SetWindowTextW(hStatus, statusStr.c_str());

    wstringstream regStream;
    regStream << L"=== REGISTERS ===\n\n"
        << L" Program Counter (PC) : 0x" << hex << (int)core.PC.getValue() << L"\n"
        << L" Memory Address (MAR) : 0x" << hex << (int)core.MAR.getValue() << L"\n"
        << L" Instruction Reg (IR) : 0x" << hex << (int)core.IR.getValue() << L"\n\n"
        << L" Accumulator A (ACC)  : " << dec << (int)core.ACC.getValue() << L"\n"
        << L" B-Register           : " << dec << (int)core.B_Reg.getValue() << L"\n"
        << L" Output Register (OUT): " << dec << (int)core.OUT_Reg.getValue() << L"\n\n"
        << L"=============================\n"
        << L" COMMON BUS VALUE: 0x" << hex << (int)core.commonBus.read();
    SetWindowTextW(hRegisters, regStream.str().c_str());

    wstring flagsStr = L"FLAGS ->  Carry [C]: " +
        wstring(core.alu.getCarryFlag() ? L"[1] HIGH !!!" : L"[0] LOW") +
        L"   |   Zero [Z]: " +
        wstring(core.alu.getZeroFlag() ? L"[1] HIGH" : L"[0] LOW");
    SetWindowTextW(hFlags, flagsStr.c_str());

    wstringstream ramStream;
    ramStream << L"=== 16x8 RAM MEMORY MATRIX ===\n\n";
    const uint8_t* rawMemory = core.ram.getMemoryRaw();
    for (int i = 0; i < 16; i++) {
        ramStream << L" Address 0x" << hex << i << L" : 0x";
        if (rawMemory[i] < 16) ramStream << L"0";
        ramStream << hex << (int)rawMemory[i];
        if (core.PC.getValue() == i || core.MAR.getValue() == i) ramStream << L" <-- [ACTIVE]";
        ramStream << L"\n";
    }
    SetWindowTextW(hRamText, ramStream.str().c_str());
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        CreateWindowW(L"Static", L"8-BIT SAP-1 CPU CONTROL PANEL", WS_VISIBLE | WS_CHILD | SS_CENTER, 10, 10, 560, 20, hWnd, NULL, NULL, NULL);
        hStatus = CreateWindowW(L"Static", L"STATUS:", WS_VISIBLE | WS_CHILD | SS_CENTER, 10, 40, 560, 20, hWnd, NULL, NULL, NULL);

        CreateWindowW(L"Button", L"CLOCK PULSE", WS_VISIBLE | WS_CHILD, 50, 80, 200, 40, hWnd, (HMENU)101, NULL, NULL);
        CreateWindowW(L"Button", L"SYSTEM RESET", WS_VISIBLE | WS_CHILD, 330, 80, 200, 40, hWnd, (HMENU)102, NULL, NULL);

        hRegisters = CreateWindowW(L"Static", L"", WS_VISIBLE | WS_CHILD | WS_BORDER, 10, 140, 270, 220, hWnd, NULL, NULL, NULL);
        hRamText = CreateWindowW(L"Static", L"", WS_VISIBLE | WS_CHILD | WS_BORDER, 300, 140, 270, 360, hWnd, NULL, NULL, NULL);
        hFlags = CreateWindowW(L"Static", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | SS_CENTER, 10, 380, 270, 40, hWnd, NULL, NULL, NULL);

        UpdateUI();
        break;

    case WM_COMMAND:
        if (LOWORD(wp) == 101) {
            if (!core.Halted) {
                core.Pulse();
                UpdateUI();
            }
            else {
                MessageBoxW(hWnd, L"Processor caught HLT command and stopped! Please trigger System Reset.", L"CPU Halted", MB_OK | MB_ICONWARNING);
            }
        }
        if (LOWORD(wp) == 102) {
            core.HardReset();
            UpdateUI();
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProcW(hWnd, msg, wp, lp);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR args, int nShow) {
    WNDCLASSW xc = { 0 };
    xc.hbrBackground = (HBRUSH)COLOR_WINDOW;
    xc.hCursor = LoadCursor(NULL, IDC_ARROW);
    xc.hInstance = hInst;
    xc.lpszClassName = L"FinalSap1Class";
    xc.lpfnWndProc = WndProc;

    if (!RegisterClassW(&xc)) return -1;

    CreateWindowW(L"FinalSap1Class", L"8-Bit SAP-1 CPU Graphical Control Dashboard", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 300, 150, 600, 540, NULL, NULL, hInst, NULL);

    MSG msg = { 0 };
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}

int main() {
    return WinMain(GetModuleHandle(NULL), NULL, GetCommandLineA(), SW_SHOWNORMAL);
}