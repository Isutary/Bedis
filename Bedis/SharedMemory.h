#pragma once

#include "pch.h"

namespace Bedis::Models
{
	class SharedMemory
	{
	public:
		SharedMemory(std::wstring_view name, const std::size_t size);
		SharedMemory(const SharedMemory& other) = delete;
		SharedMemory& operator=(const SharedMemory& other) = delete;
		~SharedMemory();
		HANDLE GetHandle() const { return m_memory; }
		void* GetBaseAddress() const { return m_baseAddress; }
		std::wstring_view GetName() const { return m_name; }
		std::size_t GetSize() const { return m_size; }
	private:
		HANDLE m_memory;
		void* m_baseAddress;
		std::wstring m_name;
		std::size_t m_size;
	};
}