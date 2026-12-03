#pragma once

#include <gmock/gmock.h>
#include <gmock/gmock-spec-builders.h>

#include "IWindowsApi.h"

class WindowsApiMock : public IWindowsApi
{
public:
	WindowsApiMock()
	{
		ON_CALL(*this, CreateSharedMemory(testing::_, testing::_)).WillByDefault(testing::Return(&m_memory));
		ON_CALL(*this, GetLastError()).WillByDefault(testing::Return(0));
		ON_CALL(*this, CloseHandle(testing::_)).WillByDefault(testing::Return(1));
		ON_CALL(*this, MapView(testing::_)).WillByDefault(testing::Return(&m_baseAddress));
		ON_CALL(*this, UnmapView(testing::_)).WillByDefault(testing::Return(1));
		ON_CALL(*this, CreateRegistrationPipe()).WillByDefault(testing::Return(&m_pipe));
		ON_CALL(*this, WaitForClientConnection(testing::_)).WillByDefault(testing::Return(1));
		ON_CALL(*this, GetPipeClientProcessId(testing::_, testing::_)).WillByDefault(testing::Return(1));
		ON_CALL(*this, WriteFile(testing::_, testing::_)).WillByDefault(testing::Return(1));
		ON_CALL(*this, FlushBuffers(testing::_)).WillByDefault(testing::Return(1));
		ON_CALL(*this, DisconnectPipe(testing::_)).WillByDefault(testing::Return(1));
	}
	MOCK_METHOD(HANDLE, CreateSharedMemory, (const std::wstring& name, std::size_t size), (override));
	MOCK_METHOD(unsigned long, GetLastError, (), (override));
	MOCK_METHOD(BOOL, CloseHandle, (HANDLE), (override));
	MOCK_METHOD(void*, MapView, (HANDLE), (override));
	MOCK_METHOD(BOOL, UnmapView, (void*), (override));
	MOCK_METHOD(HANDLE, CreateRegistrationPipe, (), (override));
	MOCK_METHOD(BOOL, WaitForClientConnection, (HANDLE), (override));
	MOCK_METHOD(BOOL, GetPipeClientProcessId, (HANDLE, unsigned long*), (override));
	MOCK_METHOD(BOOL, WriteFile, (HANDLE, const std::wstring&), (override));
	MOCK_METHOD(BOOL, FlushBuffers, (HANDLE), (override));
	MOCK_METHOD(BOOL, DisconnectPipe, (HANDLE), (override));
	HANDLE GetMemoryHandle() { return &m_memory; }
	HANDLE GetBaseAddress() { return &m_baseAddress; }
	HANDLE GetPipeHandle() { return &m_pipe; }
private:
	int m_memory = 1;
	int m_baseAddress = 1;
	int m_pipe = 1;
};