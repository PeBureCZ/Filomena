#pragma once
#include <memory>

#include "BaseApp.h"
#include "MlEvent.h"

class FilomenaApp : public BaseApp
{
public:
    FilomenaApp();
    ~FilomenaApp() = default;

    FilomenaApp(const FilomenaApp&) = delete;
    FilomenaApp(FilomenaApp&&) = delete;
    FilomenaApp operator=(const FilomenaApp&) = delete;
    FilomenaApp operator=(FilomenaApp&&) = delete;

protected:

#ifdef _DEBUG
    //used for debug testing only
    void onAppTick(double deltaTime) override;
#endif //_DEBUG

    /**window close button (X, Alt+F4): asks first when the list has unsaved changes*/
    void processCloseRequestEvent(const AppCloseRequest& closeRequestEvent) override;

private:

    /**locked: main-screen client size, no resize border / maximize box; unlocked: resizable again (ListScreen)*/
    void lockMainWindow(bool isLocked);
    void CreateListScreen();
    void CreateMainScreen();
};

