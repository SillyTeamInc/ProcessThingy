//
// Created by emi on 2/26/2026.
//
#include <Windows.h>

#include "executable_runner.hpp"

bool __stdcall DllMain(const HMODULE hModule, const DWORD fdwReason, [[maybe_unused]] LPVOID lpReserved) {
    if(fdwReason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, reinterpret_cast<LPTHREAD_START_ROUTINE>(executable_runner::main), hModule, 0, nullptr);
    }
    return true;
}
