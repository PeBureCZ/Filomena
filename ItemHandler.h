#pragma once

#include "MgeActor.h"

class ItemHandler : public MgeActor
{
public: 
	ItemHandler();

	ItemHandler(ItemHandler&) = delete;
	ItemHandler(ItemHandler&&) = delete;
	ItemHandler& operator=(ItemHandler&) = delete;
	ItemHandler& operator=(ItemHandler&&) = delete;
	~ItemHandler() = default;

private:

	void onResize();
};

