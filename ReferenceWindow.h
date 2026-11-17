#pragma once
#include "MgeWindow.h"

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>

#include "ListData.h"

namespace ReferenceWindowConstants
{
	constexpr int WIN_WIDTH_PXLS = 520;
	constexpr int OFFER_WIN_HEIGHT_PXLS = 160; //section / category / list: only the id to copy
	constexpr int ITEM_WIN_HEIGHT_PXLS = 280; //item: its id to copy + its reference
	constexpr int HEADER_HEIGHT_PXLS = 30;
	constexpr int MARGIN_PXLS = 10;
	constexpr int LABEL_HEIGHT_PXLS = 20;
	constexpr int FIELD_HEIGHT_PXLS = 50;
	constexpr int TEXT_BUTTON_WIDTH_PXLS = 150; //"Kopírovat" / "Vložit"
	constexpr unsigned int ID_TEXT_SIZE_PXLS = 32;
	constexpr unsigned int BUTTON_TEXT_SIZE_PXLS = 18;
	constexpr unsigned int LABEL_TEXT_SIZE_PXLS = 14;
}

class BudgetElement;
class MgeButton;
class MgeTextFrame;
struct CloseMgeWindowEvent;
struct KeyPressEvent;

/**reference id of a list element, opened by the reference button of an edit window (and of RenameListWindow for the list):
- offer (section / category / list): shows the id, "Kopírovat" puts it into the app clipboard (filomena::copyReferenceId())
- item: the same for the item's own id, plus its reference: typed or "Vložit" (app clipboard); accept checks it by the owner's check
  (unknown / cyclic -> message, the field is cleared), an empty field == no reference; the owner applies it in its callback.
Closes together with its owner window (CloseMgeWindowEvent with the owner id).*/
class ReferenceWindow : public MgeWindow
{
public:
	/**checks a typed reference id (ListData::checkItemReference() / checkNewItemReference())*/
	using ReferenceCheck = std::function<ListData::ReferenceResult(const std::string& referenceId)>;
	/**called with an accepted (checked) reference id before the window closes, empty == no reference*/
	using ReferenceAcceptedCallback = std::function<void(const std::string& referenceId)>;

	/**offer variant; referencingCount: number of items referencing the element, nullopt == not shown (list, a new element)*/
	ReferenceWindow(uintptr_t ownerWindowId, const std::wstring& headerText, const std::string& id, std::optional<size_t> referencingCount);
	/**item variant: id = the item's own id, referenceId = its current reference (empty == none)*/
	ReferenceWindow(uintptr_t ownerWindowId, const std::string& id, const std::string& referenceId, std::optional<size_t> referencingCount,
		ReferenceCheck checkReference, ReferenceAcceptedCallback onReferenceAccepted);

	void initialize() noexcept override;

private:
	uintptr_t m_ownerWindowId = 0;
	std::wstring m_headerText;
	std::string m_id;
	std::optional<size_t> m_referencingCount;
	bool m_isItemVariant = false;
	std::string m_initialReferenceId;
	ReferenceCheck m_checkReference;
	ReferenceAcceptedCallback m_onReferenceAccepted;

	mge::Frame m_windowBackground;
	std::shared_ptr<MgeTextFrame> m_referenceField;
	std::shared_ptr<MgeButton> m_copyButton;
	uintptr_t m_messageWindowId = 0; //0 == no message shown (this window is hidden while it is)

	void bindEvents();
	void createLabel(const FPoint& position, const std::wstring& text);
	/**plain button that looks like an input field (gray, blue when hovered)*/
	[[nodiscard]] std::shared_ptr<MgeButton> createTextButton(const FPoint& position, const std::string& text_utf8);
	void createIdRow(float y);
	void createReferenceRow(float y);

	void onCopyClick();
	void onPasteClick();
	void onAccept();
	void onKeyPress(const KeyPressEvent& event);
	void onWindowClosed(const CloseMgeWindowEvent& event);
	/**message window over this one (this one is hidden until the message closes: its texts would be drawn over the message)*/
	void showMessage(const std::wstring& header, const std::wstring& text, const std::wstring& secondLine);
	void setReferenceFieldText(const std::string& text_utf8);
	[[nodiscard]] std::string getReferenceFieldText() const;
};
