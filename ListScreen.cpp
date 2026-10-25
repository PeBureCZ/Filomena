#include "ListScreen.h"

#include "MgeButton.h"
#include "GlobalEvents.h"
#include "MgeSizer.h"
#include "MgeImage.h"
#include "MgeTextFrame.h"
#include "Definitions.h"
#include "GlobalFunctions.h"
#include "version.h"
#include "DataManager.h"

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
	
	//load need layout due to correct size of all layers
	auto loadedList = DataManager::loadData(DataManager::getSaveFilePath());
	if (!loadedList)
		return; //no save yet -> keep the empty list

	ListData::loadList(loadedList);
	m_sections.updateAllSectionButtons();
	m_categories.updateAllCategoryButtons();
	m_items.updateAllRows();
}


