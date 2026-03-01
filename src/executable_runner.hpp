//
// Created by emi on 2/26/2026.
//

#ifndef PROCESSTHINGY_EXECUTABLE_RUNNER_HPP
#define PROCESSTHINGY_EXECUTABLE_RUNNER_HPP

#include <format>
#include <string>
#include <Windows.h>

#define EXPORT extern "C" __declspec(dllexport)
#define CALL_CONV __stdcall

// dummy export, for static injection
EXPORT void CALL_CONV dummy_export();

class executable_runner {
public:
    // untested, too lazy to test lol
    template<typename... Args>
    static void log(std::format_string<Args...> fmt, Args &&... args) {
        try {
            std::string msg = std::format(fmt, std::forward<Args>(args)...);
            fputs(msg.c_str(), stdout);
        } catch (const std::format_error &) {
            fputs("log: format_error\n", stdout);
        }
    }

    static void main(HMODULE module);
};


#endif //PROCESSTHINGY_EXECUTABLE_RUNNER_HPP
