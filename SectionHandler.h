#pragma once

#include <vector>
#include <memory>
#include <string>

#include "MgeActor.h"

#include "Section.h"

class MgeSizer;
class MgeFrame;
class MgeWindow;

class SectionHandler : public MgeActor
{
public:
	SectionHandler();

	SectionHandler(SectionHandler&) = delete;
	SectionHandler(SectionHandler&&) = delete;
	SectionHandler& operator=(SectionHandler&) = delete;
	SectionHandler& operator=(SectionHandler&&) = delete;
	~SectionHandler() = default;

	void addTopBar(std::shared_ptr<MgeSizer> mainScreenSizer);
	void addSectionButton();

	std::shared_ptr<MgeSizer> getSectionSizer();

private:

	void onResize();

	void createArrowButton(bool leftArrow);
	void createSectionWindow();

	std::vector<Section> m_sections;

	std::weak_ptr<MgeSizer> m_parentSizer;
	std::shared_ptr<MgeSizer> m_sectionSizer;
	std::shared_ptr<MgeFrame> m_rightArrowBackground;
	std::shared_ptr<MgeFrame> m_leftArrowBackground;
	std::weak_ptr<MgeWindow> m_sectionAddWindow;
};

