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
    fs::path imagePath = fs::path(mgeCore::getExecutablePath()) / "images";
    MgeImage::setDefaultImageFolder(imagePath.string());
    CreateListScreen();
}

#ifdef _DEBUG
void FilomenaApp::onAppTick(double deltaTime)
{

}
#endif //_DEBUG

void FilomenaApp::processCloseRequestEvent(const AppCloseRequest& /*closeRequestEvent*/)
{
    auto listScreen = std::dynamic_pointer_cast<ListScreen>(getActualScreen());
    if (!listScreen || !listScreen->hasUnsavedChanges())
    {
        terminateApplication();
        return;
    }
    listScreen->openCloseConfirmation([this]() { terminateApplication(); });
}

void FilomenaApp::CreateListScreen()
{
    auto listScreen = std::make_shared<ListScreen>();
    setActualScreen(listScreen);
}

void FilomenaApp::CreateMainScreen()
{
    auto mainScreen = std::make_shared<MainScreen>();
    setActualScreen(mainScreen);
}
