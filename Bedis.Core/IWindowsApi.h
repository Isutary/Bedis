#pragma once

#include <string>
#include <Windows.h>

class IWindowsApi
{
public:
	virtual ~IWindowsApi() = default;
	virtual HANDLE CreateSharedMemory(const std::wstring& name, std::size_t size) = 0;
	virtual unsigned long GetLastError() = 0;
	virtual BOOL CloseHandle(HANDLE) = 0;
	virtual void* MapView(HANDLE) = 0;
	virtual BOOL UnmapView(void*) = 0;
	virtual HANDLE CreateRegistrationPipe() = 0;
	virtual BOOL WaitForClientConnection(HANDLE) = 0;
	virtual BOOL GetPipeClientProcessId(HANDLE, unsigned long*) = 0;
	virtual BOOL WriteFile(HANDLE, const std::wstring&) = 0;
	virtual BOOL FlushBuffers(HANDLE) = 0;
	virtual BOOL DisconnectPipe(HANDLE) = 0;
};

IWindowsApi& GetDefaultApi();