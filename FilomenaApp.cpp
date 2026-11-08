#include "FilomenaApp.h"

#include <filesystem>

#include "GlobalFunctions.h"
#include "MgeWidget.h"
#include "MainScreen.h"
#include "ListScreen.h"
#include "Events.h"

FilomenaApp::FilomenaApp()
	: BaseApp(false /*fullscreen*/, L"Filoména")
{
    namespace fs = std::filesystem;
    fs::path imagePath = fs::path(mgeCore::getExecutablePath()) / "images";
    MgeImage::setDefaultImageFolder(imagePath.string());

    bindEvent<OpenListScreenEvent>([this](const OpenListScreenEvent&) { CreateListScreen(); });
    bindEvent<OpenMainScreenEvent>([this](const OpenMainScreenEvent&) { CreateMainScreen(); });

    CreateMainScreen();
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
    unlockWindowSize();
    maximizeWindow(); //ignored while locked, so after the unlock
    auto listScreen = std::make_shared<ListScreen>();
    setActualScreen(listScreen);
}

void FilomenaApp::CreateMainScreen()
{
    lockWindowSize(MainScreenConstants::CLIENT_SIZE); //the main screen is drawn for one fixed size; restores a maximized window
    auto mainScreen = std::make_shared<MainScreen>();
    setActualScreen(mainScreen);
}
