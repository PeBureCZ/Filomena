#pragma once
#include "MgeWindow.h"

#include <cstdint>
#include <memory>
#include <string>
#include <optional>
#include <vector>

#include "Events.h"
#include "MgeTextInputRules.h"

namespace AddWindowConstants
{
    constexpr int WIN_WIDTH_PXLS = 500;
    constexpr int ITEM_WIN_WIDTH_PXLS = 640;
    constexpr int RENAME_LIST_WIN_WIDTH_PXLS = 620; //~600 px name field for filomena::LIST_NAME_MAX_LENGTH characters of INPUT_TEXT_SIZE_PXLS
    constexpr int WIN_HEIGHT_PXLS = 190;
    constexpr int MARGIN_PXLS = 10;
    constexpr int ICON_SIZE_PXLS = 60;
    constexpr int ITEM_VALUE_WIDTH_PXLS = 180;
    constexpr int UNIT_MENU_WIDTH_PXLS = 90;
    constexpr int UNIT_ROW_HEIGHT_PXLS = 30; //one unit in the opened roll menu (main button is ICON_SIZE_PXLS high like the other fields)
    constexpr unsigned int UNIT_TEXT_SIZE_PXLS = 20;
    //added to the default z: above other window widgets (accept button), below button texts (mgeCore::ZPositionAdditionMode::Text = +100)
    constexpr int64_t UNIT_MENU_Z_OFFSET = 50;
    constexpr int ADD_ITEM_WIN_WIDTH_PXLS = ITEM_WIN_WIDTH_PXLS + UNIT_MENU_WIDTH_PXLS + MARGIN_PXLS;
    constexpr unsigned int INPUT_TEXT_SIZE_PXLS = 38;
    constexpr unsigned int DESCRIPTION_TEXT_SIZE_PXLS = 20;
    constexpr unsigned int LABEL_TEXT_SIZE_PXLS = 14;

    constexpr size_t NAME_MAX_LENGTH = 14; //section / category name, INPUT_TEXT_SIZE_PXLS in a ~410 px field
    constexpr size_t DESCRIPTION_MAX_LENGTH = 18; //item description, DESCRIPTION_TEXT_SIZE_PXLS in a ~360 px field
}

class MgeTextFrame;
class MgeButton;
class MgeRollMenu;
class SelectIconWindow;
struct CloseMgeWindowEvent;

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
    /**unit roll menu right of the value (units from Filomena::Settings)*/
    [[nodiscard]] virtual bool hasUnit() const noexcept { return false; }
	/**an icon picked in SelectIconWindow replaces the icon (items only for now); otherwise the picker only closes*/
	[[nodiscard]] virtual bool canChangeIcon() const noexcept { return false; }
	/**false: no icon button, the name field starts at the left margin*/
	[[nodiscard]] virtual bool hasIcon() const noexcept { return true; }

    void clearFieldTexts();
    /**prefills the input fields and the icon, must be called before initialize()*/
    void setInitialValues(const std::string& text_utf8, const std::string& iconName, const std::string& description_utf8);
    /**selects the unit (empty == no unit); before initialize() it replaces the default unit from Settings, after it also updates the menu*/
    void setSelectedUnit(const std::string& unit_utf8);
    /**unit chosen in the unit menu, empty == no unit (also without a unit menu)*/
    [[nodiscard]] std::string getSelectedUnit() const { return m_selectedUnit_opt.value_or(std::string()); }
    /**image button (image from the default folder) added to the window background, nullptr before initialize()*/
    [[nodiscard]] mge::Button createImageButton(const std::string& imageName, const FPoint& position, GuiAlign alignment);

	/**the name field accepts only a number (Settings limits) instead of a name; the accepted text is finished by completeNumber()*/
	void setValueNumberRule();
	/**replaces the name field rules (default: max NAME_MAX_LENGTH characters), only after initialize()*/
	void setNameInputRules(std::vector<TextInputRule> rules);

private:
    std::shared_ptr<MgeTextFrame> m_textFrame;
	bool m_isNumberField = false; //set by setValueNumberRule()
    std::shared_ptr<MgeTextFrame> m_descriptionFrame;
    std::shared_ptr<MgeButton> m_iconButton;
    std::shared_ptr<MgeRollMenu> m_unitMenu;
	std::weak_ptr<SelectIconWindow> m_selectIconWindow;
	uintptr_t m_selectIconWindowId = 0; //0 == no picker opened yet
	FPoint m_iconButtonPosition;
    std::optional<std::string> m_selectedUnit_opt; //nullopt == not chosen yet (unit menu starts with Settings::getDefaultUnit()), empty == no unit
    mge::Frame m_windowBackground;
    std::string m_iconName;
    std::string m_initialText;
    std::string m_initialDescription;

    void createLabel(const FPoint& position, const std::wstring& text);
    void createIconButton();
	/**replaces the icon (empty == default icon) and its button*/
	void setIcon(const std::string& iconName);
	/**hides this window while the picker is open (its texts / unit menu have a higher z than the picker)*/
	void openSelectIconWindow();
	void onWindowClosed(const CloseMgeWindowEvent& event);
    void createUnitMenu(const FPoint& position);
    /**shows the unit in the menu's main button and closes the menu*/
    void onUnitSelected(const std::string& unit);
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
    AddItemWindow(const ISize& size = ISize(AddWindowConstants::ADD_ITEM_WIN_WIDTH_PXLS, AddWindowConstants::WIN_HEIGHT_PXLS));
    void initialize() noexcept override;

protected:
    void onAccept(const std::string& text, const std::string& iconName, const std::string& description) override;
    [[nodiscard]] std::wstring getHeaderText() const override;
    [[nodiscard]] std::wstring getNameLabelText() const override;
    [[nodiscard]] bool hasDescription() const noexcept override { return true; }
    [[nodiscard]] bool hasUnit() const noexcept override { return true; }
	[[nodiscard]] bool canChangeIcon() const noexcept override { return true; }
};

//renames the list (== its save file), opened by a click on the list name in the top bar; only the name field
class RenameListWindow : public AddWindow
{
public:
	explicit RenameListWindow(const std::string& listName_utf8);
	void initialize() noexcept override;

protected:
	/**sends RenameListEvent, ListScreen closes the window when the rename succeeds*/
	void onAccept(const std::string& text, const std::string& iconName, const std::string& description) override;
	[[nodiscard]] std::wstring getHeaderText() const override;
	[[nodiscard]] bool hasIcon() const noexcept override { return false; }
};
