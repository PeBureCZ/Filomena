#include "ItemHandler.h"

#include "MgeButton.h"
#include "MgeSizer.h"
#include "Definitions.h"
#include "GlobalFunctions.h"

ItemHandler::ItemHandler()
	: MgeActor(FPoint())
{
	bindEvent<resizeWindowEvent>([this](const resizeWindowEvent&) { onResize(); });
}

void ItemHandler::onResize()
{

}
