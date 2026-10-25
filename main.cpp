#pragma once
#include <memory>
#include <chrono>

#include "GlobalFunctions.h"
#include "FilomenaApp.h"

int main()
{
    auto app = std::make_shared<FilomenaApp>();
    app->runApp();
    return 0;
}