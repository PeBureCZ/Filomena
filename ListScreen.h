#pragma once

#include "MgeScreen.h"

#include <vector>
#include <memory>

class MgeFrame;
class MgeSizer;

class ListScreen : public MgeScreen
{
public:
	ListScreen() = default;

	virtual void initialize() noexcept;

private:

	void addSectionButton(std::string textOnBut);

	std::shared_ptr<MgeSizer> itemsAndSumSizer;
	std::shared_ptr<MgeSizer> sectionSizer;
};

