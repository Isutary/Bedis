#pragma once

#include <string>
#include <string_view>
#include <Windows.h>

#include "IWindowsApi.h"

namespace Bedis::Core::Models
{
	class SharedMemory
	{
	public:
		SharedMemory(const std::wstring& name, const std::size_t size, IWindowsApi& api = GetDefaultApi());
		SharedMemory(const SharedMemory& other) = delete;
		SharedMemory& operator=(const SharedMemory& other) = delete;
		~SharedMemory();
		HANDLE GetHandle() const { return m_memory; }
		void* GetBaseAddress() const { return m_baseAddress; }
		std::wstring_view GetName() const { return m_name; }
		std::size_t GetSize() const { return m_size; }
	private:
		IWindowsApi& m_api;
		HANDLE m_memory;
		void* m_baseAddress;
		std::wstring m_name;
		std::size_t m_size;
	};
}