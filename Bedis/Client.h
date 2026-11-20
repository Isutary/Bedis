#pragma once

#include "pch.h"

#include "SharedMemory.h"

class Client
{
public:
	Client(const SharedMemory& databaseMemory);
private:
	std::uint32_t m_id;
	SharedMemory m_sharedMemory;
	const SharedMemory* m_databaseMemory;
	std::thread m_readThread;
	std::thread m_writeThread;
};