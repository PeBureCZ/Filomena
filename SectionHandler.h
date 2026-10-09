#pragma once

#include <vector>
#include <memory>
#include <string>

#include "MgeActor.h"


class MgeSizer;
class MgeFrame;
class MgeWindow;
class MgeButton;
class Section;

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

	std::shared_ptr<MgeSizer> getSectionSizer();

private:

	void onResize();

	void checkIfCreateArrowButtons();
	void createArrowButton(bool leftArrow);
	void createSectionWindow();
	void createSectionButton(const std::string& name);
	void createNewSection(const std::string& name);
	void updateAllButtonNames();

	void onRightArrowClick();
	void onLeftArrowClick();
	void onSectionButtonClick(uintptr_t buttonId);

	[[nodiscard]] ISize getMaxSectionSize() const;
	[[nodiscard]] size_t getMaxSectionCount() const;

	size_t m_firstVisibleSectionIndex = 0;

	std::vector<std::unique_ptr<Section>> m_sections;
	std::vector<std::weak_ptr<MgeButton>> m_sectionButtons;

	std::weak_ptr<MgeSizer> m_parentSizer;
	std::shared_ptr<MgeSizer> m_sectionSizer;
	std::shared_ptr<MgeFrame> m_rightArrowBackground;
	std::shared_ptr<MgeFrame> m_leftArrowBackground;
	std::weak_ptr<MgeWindow> m_sectionAddWindow;
};

