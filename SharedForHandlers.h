#pragma once

#include <memory>

class MgeButton;
class MgeFrame;

struct BudgetGuiElement
{
	std::weak_ptr<MgeButton> button;
	std::weak_ptr<MgeFrame> buttonParentBorder;
};