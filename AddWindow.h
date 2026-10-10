#pragma once
#include "MgeWindow.h"	

namespace AddWindowConstants
{
    constexpr int WIN_WIDTH_PXLS = 400;
    constexpr int WIN_height_PXLS = 160;
}

class MgeTextFrame;

class AddWindow : public MgeWindow
{
public:
    AddWindow(const ISize& size = ISize(AddWindowConstants::WIN_WIDTH_PXLS, AddWindowConstants::WIN_height_PXLS));

    void initialize() noexcept override;

protected:
    mge::Frame m_windowBackground;

private:

};

class AddSectionWindow : public AddWindow
{
public:
    AddSectionWindow(const ISize& size = ISize(AddWindowConstants::WIN_WIDTH_PXLS, AddWindowConstants::WIN_height_PXLS));

    void initialize() noexcept override;
private:
    void onTextKeyEntered(const std::string& utf8Char);

    void onAcceptClick();

    std::shared_ptr<MgeTextFrame> m_textFrame;
};

