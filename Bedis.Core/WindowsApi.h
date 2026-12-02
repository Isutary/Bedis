#pragma once

#include <string>
#include <Windows.h>

#include "IWindowsApi.h"

class WindowsApi : public IWindowsApi
{
private:
	static constexpr const wchar_t* PipeName = L"\\\\.\\pipe\\bedis_registration";
	static constexpr unsigned long OutBufferSize = 512;
	static constexpr unsigned long InBufferSize = 0;
public:
	HANDLE CreateSharedMemory(const std::wstring& name, std::size_t size) override
	{
		return ::CreateFileMapping(
			INVALID_HANDLE_VALUE,
			NULL,
			PAGE_READWRITE,
			static_cast<DWORD>(size >> 32),
			static_cast<DWORD>(size),
			name.data());
	}
	unsigned long GetLastError() override
	{
		return ::GetLastError();
	}
	BOOL CloseHandle(HANDLE hObject) override
	{
		return ::CloseHandle(hObject);
	}
	void* MapView(HANDLE hMemory) override
	{
		return ::MapViewOfFile(
			hMemory,
			FILE_MAP_ALL_ACCESS,
			0,
			0,
			0);
	}
	BOOL UnmapView(void* baseAddress) override
	{
		return ::UnmapViewOfFile(baseAddress);
	}
	HANDLE CreateRegistrationPipe() override
	{
		return ::CreateNamedPipe(
			PipeName,
			PIPE_ACCESS_OUTBOUND | FILE_FLAG_FIRST_PIPE_INSTANCE,
			PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT,
			PIPE_UNLIMITED_INSTANCES,
			OutBufferSize,
			InBufferSize,
			NULL,
			NULL
		);
	}
	BOOL WaitForClientConnection(HANDLE hPipe) override
	{
		return ::ConnectNamedPipe(hPipe, NULL) ? TRUE : (::GetLastError() == ERROR_PIPE_CONNECTED);
	}
	BOOL GetPipeClientProcessId(HANDLE hPipe, unsigned long* clientId) override
	{
		return GetNamedPipeClientProcessId(hPipe, clientId);
	}
	BOOL WriteFile(HANDLE hPipe, const std::wstring& message) override
	{
		auto length = (message.size() + 1) * sizeof(wchar_t);
		return ::WriteFile(
			hPipe,
			message.data(),
			static_cast<DWORD>(length),
			NULL,
			NULL
		);
	}
	BOOL FlushBuffers(HANDLE hFile) override
	{
		return ::FlushFileBuffers(hFile);
	}
	BOOL DisconnectPipe(HANDLE hNamedPipe) override
	{
		return ::DisconnectNamedPipe(hNamedPipe);
	}
};