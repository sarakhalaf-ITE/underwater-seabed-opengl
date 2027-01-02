#include "Application.h"
#include <exception>
#include <filesystem>
#include <iostream>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

// جعل مجلد التشغيل هو مجلد ملف exe حتى تعمل المسارات النسبية دائما
static void useExeDirectory() {
#ifdef _WIN32
    wchar_t buffer[MAX_PATH];
    GetModuleFileNameW(nullptr, buffer, MAX_PATH);
    std::filesystem::path dir = std::filesystem::path(buffer).parent_path();
    if (std::filesystem::exists(dir / "Shaders"))
        std::filesystem::current_path(dir);
#endif
}

int main() {
    try {
        useExeDirectory();
        Application app;
        app.run();
    } catch (const std::exception& e) {
        std::cerr << "ERROR: " << e.what() << "\nPress Enter to exit...";
        std::cin.get();
        return 1;
    }
    return 0;
}
