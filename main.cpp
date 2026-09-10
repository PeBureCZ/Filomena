#pragma once
#include <memory>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#endif

#include "GlobalFunctions.h"
#include "FilomenaApp.h"

int main()
{
#ifdef _WIN32
    // Hide console window
    ::ShowWindow(::GetConsoleWindow(), SW_HIDE); //SW_HIDE, SW_SHOWNORMAL, SW_MAXIMIZE...
#endif
    auto app = std::make_shared<FilomenaApp>();
    app->runApp();
    app.reset(); //not necessary
    return 0;
}