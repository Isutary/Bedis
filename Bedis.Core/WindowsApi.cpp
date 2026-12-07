#include "pch.h"

#include "IWindowsApi.h"
#include "WindowsApi.h"

IWindowsApi& GetDefaultApi()
{
	static WindowsApi api{};
	return api;
}