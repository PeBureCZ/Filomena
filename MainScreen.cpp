#include "MainScreen.h"

#include "MgeFrame.h"
#include "MgeTextFrame.h"
#include "MlEvent.h"
#include "StyledButton.h"
#include "Events.h"
#include "version.h"
#include "FilomenaVersion.h"
#include "microJson.h"
#include "MgeMessageWindow.h"
#include "DataManager.h"
#include "ListName.h"
#include "OpenFileDialog.h"
#include "Settings.h"

namespace
{
	//UI label text from UTF-8 data
	[[nodiscard]] std::wstring toWide(const std::string& text_utf8)
	{
		return std::filesystem::path(std::u8string(text_utf8.begin(), text_utf8.end())).wstring();
	}
}

//layout of design/prototype/mainScreen.png fitted to 1024 x 536 (images: design/prototype/buttons/src)
constexpr FPoint HEADER_POS(40.f, 50.f);
constexpr FPoint ILLUSTRATION_POS(45.f, 176.f);
constexpr FPoint MENU_POS(526.f, 50.f);
constexpr int MENU_BUTTON_HEIGHT_PXLS = 76; //== main_*.png
constexpr int MENU_BUTTON_GAP_PXLS = 14;
constexpr FPoint VERSION_TEXT_POS(24.f, 497.f);
constexpr unsigned int VERSION_TEXT_SIZE_PXLS = 17;
constexpr MgeColor VERSION_TEXT_COLOR = MgeColor(91, 107, 140);

void MainScreen::initialize() noexcept
{
	addImage("main_background", FPoint());
	addImage("main_header", HEADER_POS);
	addImage("main_illustration", ILLUSTRATION_POS);

	addMenuButton("main_open_last", 0, [this]() { sendEvent(OpenListScreenEvent(ListToOpen::Last)); });
	addMenuButton("main_open_new", 1, [this]() { sendEvent(OpenListScreenEvent(ListToOpen::New)); });
	addMenuButton("main_open", 2, [this]() { openListFile(); });
	addMenuButton("main_settings", 3, nullptr); //todo: settings
	addMenuButton("main_exit", 4, [this]() { sendEvent(AppCloseRequest{}); });

	addVersionText();
	layout();
}

void MainScreen::addImage(const std::string& imageName, const FPoint& position)
{
	MgeImage image = MgeImage::loadImageFromDefaultFolder(imageName, GraphicItemLayer::GUI_LAYER);
	auto frame = mge::createFrame(position, image.getSize(), GraphicItemLayer::GUI_LAYER, MgeColor(255, 255, 255));
	image.setImgAbsolutePosition(position); //like MgeButton: setImage() keeps the image position
	frame->setImage(std::move(image));
	addWidget(std::move(frame));
}

void MainScreen::addMenuButton(const std::string& imageName, size_t index, VoidCallback onClick)
{
	const FPoint position(MENU_POS.x, MENU_POS.y + static_cast<float>(static_cast<int>(index) * (MENU_BUTTON_HEIGHT_PXLS + MENU_BUTTON_GAP_PXLS)));
	auto button = filomena::createStyledButton(imageName, GraphicItemLayer::GUI_LAYER, position);
	if (onClick)
		button->setOnLMBClick(std::move(onClick));
	else
		button->setIsDisabled(true); //not implemented yet: semi-transparent, no hover, no click
	_ASSERT(button->getSize().height == MENU_BUTTON_HEIGHT_PXLS);
	addWidget(std::move(button));
}

void MainScreen::addVersionText()
{
	const std::string versionText = "Filoména v." + filomenaVersion::getVersion() + "  |  MGE v" + mgeVersion::getVersion() + "  |  mjs v" + mjs::getVersion();
	addWidget(mge::createTextFrame(VERSION_TEXT_POS, ISize(600, 30), versionText, VERSION_TEXT_SIZE_PXLS,
		GraphicItemLayer::GUI_LAYER, VERSION_TEXT_COLOR));
}

void MainScreen::openListFile()
{
	const auto saveFolder = DataManager::getSaveFolder();
	std::error_code errorCode;
	std::filesystem::create_directories(saveFolder, errorCode); //nothing saved yet: the dialog needs an existing folder to start in

	const auto dialogResult = filomena::showOpenListFileDialog(saveFolder);
	if (dialogResult.m_status == filomena::OpenFileDialogResult::Status::Cancelled)
		return;
	if (dialogResult.m_status == filomena::OpenFileDialogResult::Status::Failed)
	{
		showInfoMessage(L"Otevření selhalo", L"Okno pro výběr souboru se nepodařilo otevřít.");
		return;
	}

	const auto& path = dialogResult.m_path;
	const std::string listName = filomena::getListNameFromPath(path);
	const std::wstring fileName = path.filename().wstring();
	switch (filomena::checkListFileToOpen(path, saveFolder))
	{
	case filomena::ListFileCheck::Valid:
		break;
	case filomena::ListFileCheck::OutsideSaveFolder:
		showInfoMessage(L"Otevření selhalo", L"Otevřít lze jen seznamy ze složky „" + saveFolder.wstring() + L"“.");
		return;
	case filomena::ListFileCheck::NotJsonFile:
		showInfoMessage(L"Otevření selhalo", L"Soubor „" + fileName + L"“ není seznam (.json).");
		return;
	case filomena::ListFileCheck::InvalidName:
		showInfoMessage(L"Otevření selhalo", L"Název „" + toWide(listName) + L"“ nelze použít jako název seznamu.");
		return;
	}

	//checked here, so a damaged file keeps the main screen; ListScreen then loads it again as the last list
	if (!DataManager::loadData(path))
	{
		showInfoMessage(L"Otevření selhalo", L"Seznam „" + fileName + L"“ se nepodařilo načíst.");
		return;
	}

	Filomena::Settings::setLastListName(listName);
	bool isSaved = Filomena::Settings::save(Filomena::Settings::getConfigFilePath());
	_ASSERT(isSaved); //the list still opens, only the next start does not remember it
	sendEvent(OpenListScreenEvent(ListToOpen::Last));
}

void MainScreen::showInfoMessage(const std::wstring& header, const std::wstring& text)
{
	if (auto previousWindow = m_messageWindow.lock())
		previousWindow->closeWindow();

	auto messageWindow = mge::createMessageWindow(header,
		MgeMessageLabel{ text },
		MgeMessageButton{ L"Rozumím", nullptr });
	m_messageWindow = messageWindow;
	addWidget(std::move(messageWindow));
}
