#pragma once
#include "AddWindow.h"

#include <memory>
#include <string>

#include "BudgetElement.h"

//edits or deletes an existing section / category / item
class EditWindow : public AddWindow
{
public:
    explicit EditWindow(const std::shared_ptr<BudgetElement>& element);

    void initialize() noexcept override;

protected:
    void onAccept(const std::string& text, const std::string& iconName, const std::string& description) override;
    [[nodiscard]] std::wstring getHeaderText() const override;
    [[nodiscard]] std::wstring getNameLabelText() const override;
    [[nodiscard]] bool hasDescription() const noexcept override;
    [[nodiscard]] bool hasUnit() const noexcept override;
	[[nodiscard]] bool canChangeIcon() const noexcept override;
	[[nodiscard]] bool hasReferenceButton() const noexcept override { return true; }
	/**item: its id + its reference; section / category: its id to copy (ReferenceWindow)*/
	void openReferenceWindow() override;

private:
    std::weak_ptr<BudgetElement> m_element;
    BudgetElement::ElementType m_type = BudgetElement::ElementType::Unknow;

    void onDeleteClick();
	/**item ReferenceWindow accepted: sets / removes the reference (SetItemReferenceEvent) and (un)locks the value field*/
	void onReferenceAccepted(const std::string& referenceId);
    [[nodiscard]] static ISize getWindowSize(const std::shared_ptr<BudgetElement>& element) noexcept;
};
