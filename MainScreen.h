#pragma once

#include <string>
#include <memory>

#include "MgeScreen.h"

class MgeMessageWindow;

namespace MainScreenConstants
{
	constexpr ISize CLIENT_SIZE(1024, 536);
}

class MainScreen : public MgeScreen
{
public:
	MainScreen() = default;

	void initialize() noexcept override;

private:
	void addImage(const std::string& imageName, const FPoint& position);
	void addMenuButton(const std::string& imageName, size_t index, VoidCallback onClick);
	void addVersionText();
	void openListFile();
	void showInfoMessage(const std::wstring& header, const std::wstring& text);

	std::weak_ptr<MgeMessageWindow> m_messageWindow;
};

