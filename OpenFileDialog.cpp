#include "OpenFileDialog.h"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shobjidl.h>
#include <wrl/client.h>

namespace
{
	using Microsoft::WRL::ComPtr;
	using Status = filomena::OpenFileDialogResult::Status;

	constexpr COMDLG_FILTERSPEC LIST_FILE_FILTERS[] = { { L"Seznamy (*.json)", L"*.json" } };
	constexpr const wchar_t* DIALOG_TITLE = L"Otevřít seznam";

	//COM objects must be released before CoUninitialize(): they live only in this function
	[[nodiscard]] filomena::OpenFileDialogResult runDialog(const std::filesystem::path& folder)
	{
		ComPtr<IFileOpenDialog> dialog;
		if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog))))
			return { Status::Failed };

		DWORD options = 0;
		if (FAILED(dialog->GetOptions(&options))
			|| FAILED(dialog->SetOptions(options | FOS_FORCEFILESYSTEM | FOS_FILEMUSTEXIST | FOS_PATHMUSTEXIST | FOS_NOCHANGEDIR))
			|| FAILED(dialog->SetFileTypes(static_cast<UINT>(std::size(LIST_FILE_FILTERS)), LIST_FILE_FILTERS))
			|| FAILED(dialog->SetTitle(DIALOG_TITLE)))
			return { Status::Failed };

		//SetFolder (not SetDefaultFolder): always the given folder, never the one Windows remembers from the last use
		ComPtr<IShellItem> folderItem;
		if (SUCCEEDED(SHCreateItemFromParsingName(folder.c_str(), nullptr, IID_PPV_ARGS(&folderItem))))
			dialog->SetFolder(folderItem.Get());

		//the app window is the active window of this thread: the dialog is modal to it
		const HRESULT showResult = dialog->Show(GetActiveWindow());
		if (showResult == HRESULT_FROM_WIN32(ERROR_CANCELLED))
			return { Status::Cancelled };
		if (FAILED(showResult))
			return { Status::Failed };

		ComPtr<IShellItem> selectedItem;
		PWSTR selectedPath = nullptr;
		if (FAILED(dialog->GetResult(&selectedItem)) || FAILED(selectedItem->GetDisplayName(SIGDN_FILESYSPATH, &selectedPath)))
			return { Status::Failed };

		filomena::OpenFileDialogResult result{ Status::Selected, std::filesystem::path(selectedPath) };
		CoTaskMemFree(selectedPath);
		return result;
	}
}

namespace filomena
{
	OpenFileDialogResult showOpenListFileDialog(const std::filesystem::path& folder)
	{
		//S_FALSE == COM already initialized on this thread: still needs its own CoUninitialize()
		const HRESULT initResult = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
		if (FAILED(initResult) && initResult != RPC_E_CHANGED_MODE) //another mode already set: usable, but not ours to uninitialize
			return { OpenFileDialogResult::Status::Failed };

		OpenFileDialogResult result = runDialog(folder);

		if (SUCCEEDED(initResult))
			CoUninitialize();
		return result;
	}
}
