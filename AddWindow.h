#pragma once
#include "MgeWindow.h"

#include <string>

#include "Events.h"

namespace AddWindowConstants
{
    constexpr int WIN_WIDTH_PXLS = 500;
    constexpr int ITEM_WIN_WIDTH_PXLS = 640;
    constexpr int WIN_HEIGHT_PXLS = 190;
    constexpr int MARGIN_PXLS = 10;
    constexpr int ICON_SIZE_PXLS = 60;
    constexpr int ITEM_VALUE_WIDTH_PXLS = 180;
    constexpr unsigned int INPUT_TEXT_SIZE_PXLS = 38;
    constexpr unsigned int DESCRIPTION_TEXT_SIZE_PXLS = 20;
    constexpr unsigned int LABEL_TEXT_SIZE_PXLS = 14;
    constexpr MgeColor ACCEPT_MOUSE_OVER_COLOR = MgeColor(200, 255, 200);
    constexpr MgeColor REMOVE_MOUSE_OVER_COLOR = MgeColor(255, 200, 200);
}

class MgeTextFrame;
class MgeButton;

class AddWindow : public MgeWindow
{
public:
    AddWindow(const ISize& size = ISize(AddWindowConstants::WIN_WIDTH_PXLS, AddWindowConstants::WIN_HEIGHT_PXLS));

    void initialize() noexcept override;

protected:

    //called with non-empty name/value from the input field (by Enter or by the accept button)
    virtual void onAccept(const std::string& text, const std::string& iconName, const std::string& description) = 0;
    [[nodiscard]] virtual std::wstring getHeaderText() const = 0;
    [[nodiscard]] virtual std::wstring getNameLabelText() const;
    //only items have a description
    [[nodiscard]] virtual bool hasDescription() const noexcept { return false; }

    void clearFieldTexts();
    /**prefills the input fields and the icon, must be called before initialize()*/
    void setInitialValues(const std::string& text_utf8, const std::string& iconName, const std::string& description_utf8);
    /**image button (image from the default folder) added to the window background, nullptr before initialize()*/
    [[nodiscard]] mge::Button createImageButton(const std::string& imageName, const FPoint& position, GuiAlign alignment, const MgeColor& mouseOverColor);

	void setValueNumberValidator();

private:
    std::shared_ptr<MgeTextFrame> m_textFrame;
    std::shared_ptr<MgeTextFrame> m_descriptionFrame;
    std::shared_ptr<MgeButton> m_iconButton;
    mge::Frame m_windowBackground;
    std::string m_iconName;
    std::string m_initialText;
    std::string m_initialDescription;

    void createLabel(const FPoint& position, const std::wstring& text);
    void createIconButton(const FPoint& position);
    [[nodiscard]] std::shared_ptr<MgeTextFrame> createInputField(const FPoint& position, const ISize& size, unsigned int textSize_pxls,
        GuiAlign textAlign, const std::string& initialText_utf8);

    void onAcceptClick();
    void onKeyClick(const KeyPressEvent& event);
    [[nodiscard]] static std::string getFieldText(const std::shared_ptr<MgeTextFrame>& textFrame);
};

class AddSectionWindow : public AddWindow
{
public:
    using AddWindow::AddWindow;

protected:
    void onAccept(const std::string& text, const std::string& iconName, const std::string& description) override;
    [[nodiscard]] std::wstring getHeaderText() const override;
};

class AddCategoryWindow : public AddWindow
{
public:
    using AddWindow::AddWindow;

protected:
    void onAccept(const std::string& text, const std::string& iconName, const std::string& description) override;
    [[nodiscard]] std::wstring getHeaderText() const override;
};

class AddItemWindow : public AddWindow
{
public:
    AddItemWindow(const ISize& size = ISize(AddWindowConstants::ITEM_WIN_WIDTH_PXLS, AddWindowConstants::WIN_HEIGHT_PXLS));
    void initialize() noexcept override;

protected:
    void onAccept(const std::string& text, const std::string& iconName, const std::string& description) override;
    [[nodiscard]] std::wstring getHeaderText() const override;
    [[nodiscard]] std::wstring getNameLabelText() const override;
    [[nodiscard]] bool hasDescription() const noexcept override { return true; }
};
