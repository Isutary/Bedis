#include "pch.h"

namespace Bedis::Models::Tests
{
	//class WindowsApiMock : public IWindowsApi
	//{
	//public:
	//	MOCK_METHOD(HANDLE, CreateMapping, (HANDLE, LPSECURITY_ATTRIBUTES, DWORD, DWORD, DWORD, LPCWSTR), (override));
	//	MOCK_METHOD(DWORD, GetLastError, (), (override));
	//	MOCK_METHOD(BOOL, CloseHandle, (HANDLE), (override));
	//	MOCK_METHOD(LPVOID, MapViewOfFile, (HANDLE, DWORD, DWORD, DWORD, SIZE_T), (override));
	//	MOCK_METHOD(BOOL, UnmapViewOfFile, (LPCVOID), (override));
	//};

	//TEST(SharedMemoryTest, ThrowsIfCantCreateFileMapping)
	//{
	//	testing::AssertionSuccess();
	//	auto mock = WindowsApiMock();
	//	//EXPECT_CALL(mock, CreateMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 100, 100, L"UnitTest")).Times(1);

	//	//ASSERT_ANY_THROW(SharedMemory(L"UnitTest", 100, mock));
	//}
}