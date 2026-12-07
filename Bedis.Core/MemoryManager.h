#pragma once

#include <cstdint>
#include <list>
#include <memory>

#include <string>

#include "IWindowsApi.h"
#include "SharedMemory.h"

namespace Bedis::Core::Managers
{
	using SharedMemory = Bedis::Core::Models::SharedMemory;

	class MemoryManager
	{
	public:
		MemoryManager(std::size_t databaseSize = 65536, IWindowsApi& api = GetDefaultApi()) : m_api(api), m_database(SharedMemory(L"database", databaseSize, m_api)) {}
		MemoryManager(const MemoryManager& other) = delete;
		MemoryManager& operator=(const MemoryManager& other) = delete;
		SharedMemory* CreateMemory(std::wstring name, std::size_t size);
		void DeleteMemory(std::wstring name);
		SharedMemory* GetMemory(std::wstring name) const;
		const SharedMemory& GetDatabase() const { return m_database; }
	private:
		IWindowsApi& m_api;
		SharedMemory m_database;
		std::list<std::unique_ptr<SharedMemory>> m_clients;
		std::list<std::unique_ptr<SharedMemory>>::const_iterator find(std::wstring name) const;
	};
}