#pragma once

#include <cstdint>
#include <list>
#include <memory>

#include "Client.h"
#include "MemoryManager.h"

namespace Bedis::Core::Managers
{
	using Client = Bedis::Core::Models::Client;

	class ClientManager
	{
	public:
		ClientManager(MemoryManager& memoryManager) : m_memoryManager(&memoryManager) {}
		ClientManager(const ClientManager& other) = delete;
		ClientManager& operator=(const ClientManager& other) = delete;
		Client* CreateClient(std::uint32_t id);
		void DeleteClient(std::uint32_t id);
		Client* GetClient(std::uint32_t id);
	private:
		MemoryManager* m_memoryManager;
		std::list<std::unique_ptr<Client>> m_clients;
		std::list<std::unique_ptr<Client>>::const_iterator find(std::uint32_t id);
	};
}