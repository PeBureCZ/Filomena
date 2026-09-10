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


  //  auto window = ml::getRenderWindow();
  //  _ASSERT(window);

  //  if (window)
  //  {
  //      HWND hwnd = window->getNativeHandle();

  //      ShowWindow(hwnd, SW_MAXIMIZE);

  //      // Force Windows to process pending messages
  //      MSG msg;
  //      while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
  //      {
  //          TranslateMessage(&msg);
  //          DispatchMessage(&msg);
  //      }

		////wait until SFML has processed the resize event and updated its internal state
  //      while (window->isOpen())
  //      {
  //          // Process SFML events first
  //          while (const auto event = window->pollEvent())
  //          {
  //              if (event->is<sf::Event::Resized>())
  //              {
  //                  // SFML now knows the new window size.

  //                  CreateListScreen();
  //                  return;
  //              }
  //          }
  //      }
  //  }
}
