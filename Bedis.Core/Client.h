#pragma once

#include <string_view>
#include <thread>

#include "SharedMemory.h"

namespace Bedis::Core::Models
{
	class Client
	{
	public:
		Client(std::uint32_t id, const SharedMemory& database, SharedMemory* memory) : m_id(id), m_database(&database), m_memory(memory) {}
		const std::uint32_t GetId() const { return m_id; }
		std::wstring_view GetMemoryName() const { return m_memory->GetName(); }
	private:
		std::uint32_t m_id;
		SharedMemory* m_memory;
		const SharedMemory* m_database;
		std::thread m_readThread;
		std::thread m_writeThread;
	};
}