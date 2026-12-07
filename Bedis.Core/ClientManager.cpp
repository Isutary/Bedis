#include "pch.h"

#include <algorithm>
#include <cstdint>
#include <list>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "ClientManager.h"

namespace Bedis::Core::Managers
{
	Client* ClientManager::CreateClient(std::uint32_t id)
	{
		auto it = find(id);
		if (it != m_clients.cend())
		{
			throw std::runtime_error("Client with provided id already exists.");
		}

		auto memory = m_memoryManager->CreateMemory(std::to_wstring(id), 65536);
		auto client = std::make_unique<Client>(id, m_memoryManager->GetDatabase(), memory);
		auto ptr = client.get();

		m_clients.push_back(std::move(client));

		return ptr;
	}

	void ClientManager::DeleteClient(std::uint32_t id)
	{
		auto it = find(id);
		if (it == m_clients.cend())
		{
			return;
		}

		m_clients.erase(it);
	}

	Client* ClientManager::GetClient(std::uint32_t id)
	{
		auto it = find(id);
		if (it == m_clients.cend())
		{
			throw std::runtime_error("Client with provided id doesn't exist.");
		}

		return it->get();
	}

	std::list<std::unique_ptr<Client>>::const_iterator ClientManager::find(std::uint32_t id)
	{
		auto it = std::find_if(
			m_clients.begin(),
			m_clients.end(),
			[&id](const std::unique_ptr<Client>& current) -> bool { return current->GetId() == id; });

		return it;
	}
}
