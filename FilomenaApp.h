#pragma once
#include <memory>

#include "BaseApp.h"
#include "MlEvent.h"

class MgeScreen;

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

private:

    void CreateListScreen();
    void CreateMainScreen();

    std::shared_ptr<MgeScreen> actualScreen;
};

