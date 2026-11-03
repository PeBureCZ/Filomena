#pragma once
#include "MgeWindow.h"

#include <string>

#include "Events.h"

namespace AddWindowConstants
{
    constexpr int WIN_WIDTH_PXLS = 400;
    constexpr int WIN_height_PXLS = 160;
    constexpr unsigned int INPUT_TEXT_SIZE_PXLS = 38;
}

class MgeTextFrame;

class AddWindow : public MgeWindow
{
public:
    AddWindow(const ISize& size = ISize(AddWindowConstants::WIN_WIDTH_PXLS, AddWindowConstants::WIN_height_PXLS));

    void initialize() noexcept override;

protected:
    //called with non-empty text from the input field (by Enter or by the accept button)
    virtual void onAcceptText(const std::string& text) = 0;
    [[nodiscard]] virtual std::wstring getHeaderText() const = 0;

    void clearFieldText();

private:
    std::shared_ptr<MgeTextFrame> m_textFrame;
    mge::Frame m_windowBackground;

    void onAcceptClick();
    void onKeyClick(const KeyPressEvent& event);
    [[nodiscard]] std::string getFieldText() const;
};

class AddSectionWindow : public AddWindow
{
public:
    using AddWindow::AddWindow;

protected:
    void onAcceptText(const std::string& text) override;
    [[nodiscard]] std::wstring getHeaderText() const override;
};

class AddCategoryWindow : public AddWindow
{
public:
    using AddWindow::AddWindow;

protected:
    void onAcceptText(const std::string& text) override;
    [[nodiscard]] std::wstring getHeaderText() const override;
};

class AddItemWindow : public AddWindow
{
public:
    using AddWindow::AddWindow;

protected:
    void onAcceptText(const std::string& text) override;
    [[nodiscard]] std::wstring getHeaderText() const override;
};

