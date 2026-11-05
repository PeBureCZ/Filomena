#include <crtdbg.h>

#include <gtest/gtest.h>

int main(int argc, char** argv)
{
#ifdef _DEBUG
	//a failed _ASSERT is printed to stderr instead of opening a blocking dialog
	_CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
	_CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDERR);
#endif //_DEBUG

	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}
