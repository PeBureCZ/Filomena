#pragma once

#include <filesystem>

//the Windows "Open" dialog (IFileOpenDialog); the only Win32 code in Filomena, the rest of the window control is the engine's
namespace filomena
{
	struct OpenFileDialogResult
	{
		enum class Status
		{
			Selected,
			Cancelled,
			Failed, //the dialog could not be created / shown
		};

		Status m_status = Status::Failed;
		std::filesystem::path m_path; //only with Selected
	};

	/**modal "Open" dialog for one existing *.json file, always starting in folder (it must exist); blocks until the user closes it*/
	[[nodiscard]] OpenFileDialogResult showOpenListFileDialog(const std::filesystem::path& folder);
}
