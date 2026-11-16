#include "FilomenaApp.h"

#include <filesystem>

#include "GlobalFunctions.h"
#include "MgeWidget.h"
#include "MainScreen.h"
#include "ListScreen.h"
#include "Events.h"
#include "Settings.h"
#include "Definitions.h"

FilomenaApp::FilomenaApp()
	: BaseApp(false /*fullscreen*/, L"Filoména")
{
	MgeImage::setDefaultImageFolder(mgeCore::getExecutableLocation() / GUI_IMAGE_FOLDER);
	Filomena::Settings::loadOrRepair(Filomena::Settings::getConfigFilePath()); //before any screen reads a setting

	bindEvent<OpenListScreenEvent>([this](const OpenListScreenEvent& event) { createListScreen(event.m_listToOpen); });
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

void FilomenaApp::createListScreen(ListToOpen listToOpen)
{
    unlockWindowSize();
    maximizeWindow(); //ignored while locked, so after the unlock
    auto listScreen = std::make_shared<ListScreen>(listToOpen);
    setActualScreen(listScreen);
}

void FilomenaApp::CreateMainScreen()
{
    lockWindowSize(MainScreenConstants::CLIENT_SIZE); //the main screen is drawn for one fixed size; restores a maximized window
    auto mainScreen = std::make_shared<MainScreen>();
    setActualScreen(mainScreen);
}
