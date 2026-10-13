#include "FilomenaApp.h"

#include <Windows.h>
#include <SFML/Window/WindowHandle.hpp>

#include "GlobalFunctions.h"
#include "MgeWidget.h"
#include "MainScreen.h"
#include "ListScreen.h"
#include "MlWrapper.h"


FilomenaApp::FilomenaApp() : BaseApp()
{
    mgeCore::setThisThreadAsMain();
    namespace fs = std::filesystem;
    fs::path executablePath = mgeCore::getExecutablePath();
#define RELEASE_IN_BUILD_FOLDER
#if defined _DEBUG || defined RELEASE_IN_BUILD_FOLDER
    fs::path imagePath = executablePath / ".." / ".." / "images";
    MgeImage::setDefaultImageFolder(imagePath.string());
#else
    executablePath += "\\images";
    MgeImage::setDefaultImageFolder(executablePath.string());
#endif
    CreateListScreen();
}

#ifdef _DEBUG
void FilomenaApp::onAppTick(double deltaTime)
{

}
#endif //_DEBUG

void FilomenaApp::CreateListScreen()
{
    auto listScreen = std::make_shared<ListScreen>();
    actualScreen = listScreen;
    setActualScreen(listScreen);
}

void FilomenaApp::CreateMainScreen()
{
    auto mainScreen = std::make_shared<MainScreen>();
    actualScreen = mainScreen;
    setActualScreen(mainScreen);
}
