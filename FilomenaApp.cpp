#include "FilomenaApp.h"

#include <Windows.h>
//todo: remove SFML include
#include <SFML/Graphics/RenderWindow.hpp>

#include "GlobalFunctions.h"
#include "MgeWidget.h"
#include "MainScreen.h"
#include "ListScreen.h"
#include "MlWrapper.h"
#include "Events.h"


FilomenaApp::FilomenaApp() : BaseApp()
{
    mgeCore::setThisThreadAsMain();
    namespace fs = std::filesystem;
    fs::path imagePath = fs::path(mgeCore::getExecutablePath()) / "images";
    MgeImage::setDefaultImageFolder(imagePath.string());

    bindEvent<OpenListScreenEvent>([this](const OpenListScreenEvent&) { CreateListScreen(); });
    bindEvent<OpenMainScreenEvent>([this](const OpenMainScreenEvent&) { lockMainWindow(true); CreateMainScreen(); });

    lockMainWindow(true);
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

//todo: should be handled by MGE
void FilomenaApp::lockMainWindow(bool isLocked)
{
    auto renderWindow = ML_wrapper::getGlobalMlWrapper()->getRenderWindow();
    _ASSERT(renderWindow);
    if (!renderWindow)
        return;

    //no resize border and no maximize box while locked (the main screen is drawn for one fixed size)
    const HWND windowHandle = renderWindow->getNativeHandle();
    constexpr LONG_PTR RESIZE_STYLES = WS_THICKFRAME | WS_MAXIMIZEBOX;
    const LONG_PTR style = GetWindowLongPtrW(windowHandle, GWL_STYLE);
    SetWindowLongPtrW(windowHandle, GWL_STYLE, isLocked ? (style & ~RESIZE_STYLES) : (style | RESIZE_STYLES));
    SetWindowPos(windowHandle, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);

    if (!isLocked)
        return;

    //client size == the main screen design, centered on the desktop
    const ISize clientSize = MainScreenConstants::CLIENT_SIZE;
    renderWindow->setSize(sf::Vector2u(static_cast<unsigned int>(clientSize.width), static_cast<unsigned int>(clientSize.height)));
    RECT windowRect{};
    GetWindowRect(windowHandle, &windowRect);
    const sf::Vector2u desktopSize = sf::VideoMode::getDesktopMode().size;
    const int x = (static_cast<int>(desktopSize.x) - (windowRect.right - windowRect.left)) / 2;
    const int y = (static_cast<int>(desktopSize.y) - (windowRect.bottom - windowRect.top)) / 2;
    renderWindow->setPosition(sf::Vector2i((std::max)(0, x), (std::max)(0, y)));
}

void FilomenaApp::CreateListScreen()
{
    lockMainWindow(false);
    auto listScreen = std::make_shared<ListScreen>();
    setActualScreen(listScreen);
}

void FilomenaApp::CreateMainScreen()
{
    auto mainScreen = std::make_shared<MainScreen>();
    setActualScreen(mainScreen);
}
