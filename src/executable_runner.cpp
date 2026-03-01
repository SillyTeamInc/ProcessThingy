//
// Created by emi on 2/26/2026.
//

#include "executable_runner.hpp"

#include <cstdio>
#include <iostream>
#include <string>

void dummy_export() {

}

void executable_runner::main(HMODULE module) {
    AllocConsole();

    freopen("CONIN$", "r", stdin);
    freopen("CONOUT$", "w", stdout);
    freopen("CONOUT$", "w", stderr);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) {
        return;
    }
    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) {
        return;
    }
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    if (!SetConsoleMode(hOut, dwMode)) {
        return;
    }

    log("[Executable Runner]\n");
    log("Type the path of an executable to run it. Type 'cancel' to exit.\n");
    log("(calls are made using ShellExecuteA.)\n");

    std::string input;
    while (true) {
        log("> ");
        std::getline(std::cin, input);

        if (input == "cancel") {
            printf("Exiting executable runner.\n");
            break;
        }

        HINSTANCE result = ShellExecuteA(nullptr, "open", input.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        if (reinterpret_cast<uintptr_t>(result) <= 32) {
            log("Failed to execute '{}'. Error code: 0x{:X}\n", input, reinterpret_cast<uintptr_t>(result));
        } else {
            log("Successfully executed '{}'. ShellExecuteA returned: 0x{:X}\n", input, reinterpret_cast<uintptr_t>(result));
        }
    }

    // note: if any other dlls are injected into the process,
    // they will inherit this console and this will cause
    // their console to be shared
    fclose(stdout);
    fclose(stdin);
    fclose(stderr);
    FreeConsole();

    FreeLibraryAndExitThread(module, 0);
}
