#include "ListScreen.h"

#include "MgeButton.h"
#include "GlobalEvents.h"
#include "MgeSizer.h"
#include "MgeImage.h"
#include "MgeTextFrame.h"
#include "Definitions.h"
#include "GlobalFunctions.h"
#include "version.h"

void ListScreen::initialize() noexcept
{
	auto mainScreenSizer = mge::createSizer(SizerType::VERTICAL);
	addWidget(mainScreenSizer);

	m_sections.addTopBar(mainScreenSizer);

	auto contentPanelSizer = mge::createSizer(SizerType::HORIZONTAL);
	mainScreenSizer->addWidget(contentPanelSizer);
	m_categories.addLeftCategoryBar(contentPanelSizer);

	m_items.addItemBar(contentPanelSizer);


	layout();
}


