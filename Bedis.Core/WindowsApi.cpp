#include "pch.h"

#include "WindowsApi.h"

IWindowsApi& GetDefaultApi()
{
	static WindowsApi api{};
	return api;
}