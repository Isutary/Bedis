#include "pch.h"

#include <algorithm>
#include <list>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "MemoryManager.h"

namespace Bedis::Core::Managers
{
	SharedMemory* MemoryManager::CreateMemory(std::wstring name, std::size_t size)
	{
		auto it = find(name);
		if (it != m_clients.cend())
		{
			throw std::runtime_error("Shared memory region with provided name already exists.");
		}

		auto memory = std::make_unique<SharedMemory>(name, size, m_api);
		auto ptr = memory.get();

		m_clients.push_back(std::move(memory));

		return ptr;
	}

	void MemoryManager::DeleteMemory(std::wstring name)
	{
		auto it = find(name);
		if (it == m_clients.cend())
		{
			return;
		}

		m_clients.erase(it);
	}

	SharedMemory* MemoryManager::GetMemory(std::wstring name) const
	{
		auto it = find(name);
		if (it == m_clients.cend())
		{
			throw std::runtime_error("Shared memory region with provided name doesn't exist.");
		}

		return it->get();
	}

	std::list<std::unique_ptr<SharedMemory>>::const_iterator MemoryManager::find(std::wstring name) const
	{
		auto it = std::find_if(
			m_clients.begin(),
			m_clients.end(),
			[&name](const std::unique_ptr<SharedMemory>& current) -> bool { return current->GetName() == name; });

		return it;
	}
}