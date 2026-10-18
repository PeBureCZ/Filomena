#pragma once
#include "MgeWindow.h"	

#include <string>

#include "Events.h"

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
    void setValueText(const std::string& value);


protected:
    void onTextKeyEntered(const std::string& utf8Char);
    std::string getFiledText();
    virtual void onAcceptClick() = 0;

    std::shared_ptr<MgeTextFrame> m_textFrame;
    mge::Frame m_windowBackground;
    void onKeyClick(const KeyPressEvent& event);
};

class AddSectionWindow : public AddWindow
{
public:
    AddSectionWindow(const ISize& size = ISize(AddWindowConstants::WIN_WIDTH_PXLS, AddWindowConstants::WIN_height_PXLS));
    void onAcceptClick() override;
    void initialize() noexcept override;

private:
};

class AddCategoryWindow : public AddWindow
{
public:
    AddCategoryWindow(const ISize& size = ISize(AddWindowConstants::WIN_WIDTH_PXLS, AddWindowConstants::WIN_height_PXLS));
    void onAcceptClick() override;
    void initialize() noexcept override;
private:
};

class AddItemWindow : public AddWindow
{
public:
    AddItemWindow(const ISize& size = ISize(AddWindowConstants::WIN_WIDTH_PXLS, AddWindowConstants::WIN_height_PXLS));
    void onAcceptClick() override;
    void initialize() noexcept override;
};

