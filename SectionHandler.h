#pragma once

#include <vector>
#include <memory>
#include <string>
#include <string_view>

#include "MgeActor.h"
#include "SharedForHandlers.h"


class MgeSizer;
class MgeFrame;
class MgeButton;
class AddWindow;
class BudgetElement;

class SectionHandler : public MgeActor
{
public:
	SectionHandler();

	SectionHandler(SectionHandler&) = delete;
	SectionHandler(SectionHandler&&) = delete;
	SectionHandler& operator=(SectionHandler&) = delete;
	SectionHandler& operator=(SectionHandler&&) = delete;
	~SectionHandler();

	void addTopBar(std::shared_ptr<MgeSizer> mainScreenSizer);

	void onAddSection(const std::string& name = "undefined");
	void updateListName();

	void updateAllSectionButtons();

	std::shared_ptr<MgeSizer> getSectionSizer();

private:

	void onResize();

	void createArrowButtonsIfNeeded();
	void createArrowButton(bool leftArrow);
	void createSectionWindow();
	void createSectionButton(const std::string& name);
	void createNewSection(const std::string& name, const std::string& iconName, const std::string& id); //name is value
	void makeLayout();

	void onRightArrowClick();
	void onLeftArrowClick();
	void onSectionButtonClick(uintptr_t buttonId);
	void onSectionButtonRmbClick(uintptr_t buttonId);
	void onAcceptCreateSectionEvent(const std::string& newSectionName, const std::string& iconName, const std::string& id);
	void resetActiveButton();

	[[nodiscard]] ISize getMaxSectionSize() const;
	[[nodiscard]] size_t getMaxSectionCount() const;

	size_t m_firstVisibleSectionIndex = 0;

	std::vector<BudgetGuiElement> m_sectionGuiElements;

	std::weak_ptr<MgeSizer> m_parentSizer;
	std::shared_ptr<MgeSizer> m_sectionSizer;
	std::shared_ptr<MgeFrame> m_rightArrowBackground;
	std::shared_ptr<MgeFrame> m_leftArrowBackground;
	std::shared_ptr<MgeButton> m_listNameButton;
	std::weak_ptr<AddWindow> m_sectionAddWindow;
};

