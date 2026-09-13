#pragma once

#include <vector>
#include <memory>
#include <string>

#include "MgeActor.h"

class MgeButton;
class MgeSizer;

class SectionHandler : MgeActor
{
public:
	SectionHandler();

	void addTopBar(std::shared_ptr<MgeSizer> mainScreenSizer);
	void addSectionButton();

	std::shared_ptr<MgeSizer> getSectionSizer();

private:

	void onResize();

	std::weak_ptr<MgeSizer> m_parentSizer;

	std::shared_ptr<MgeSizer> sectionSizer;
	std::vector<std::weak_ptr<MgeButton>> sectionButtons;
};

