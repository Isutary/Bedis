#include "SharedMemory.h"

namespace Bedis::Models
{
	SharedMemory::SharedMemory(std::wstring_view name, const std::size_t size)
	{
		auto memory = CreateFileMapping(
			INVALID_HANDLE_VALUE,
			NULL,
			PAGE_READWRITE,
			static_cast<DWORD>(size >> 32),
			static_cast<DWORD>(size),
			name.data()
		);

		auto errorCode = GetLastError();
		if (memory == NULL)
		{
			auto error = std::format("Error while creating shared memory. Error: {}", errorCode);
			throw std::runtime_error(error);
		}
		else if (errorCode == ERROR_ALREADY_EXISTS)
		{
			CloseHandle(memory);
			throw std::runtime_error("Object with specified name already exists.");
		}

		auto address = MapViewOfFile(
			memory,
			FILE_MAP_ALL_ACCESS,
			(DWORD)0,
			(DWORD)0,
			size
		);

		if (address == NULL)
		{
			CloseHandle(memory);
			auto error = std::format("Error while mapping shared memory. Error: {}", GetLastError());
			throw std::runtime_error(error);
		}

		m_memory = memory;
		m_baseAddress = address;
		m_name = std::wstring(name);
		m_size = size;
	}

	SharedMemory::~SharedMemory()
	{
		UnmapViewOfFile(m_baseAddress);
		CloseHandle(m_memory);
	}
}