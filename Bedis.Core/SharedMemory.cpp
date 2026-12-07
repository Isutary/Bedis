#include "pch.h"

#include <format>
#include <stdexcept>
#include <string>
#include <Windows.h>

#include "IWindowsApi.h"
#include "SharedMemory.h"

namespace Bedis::Core::Models
{
	SharedMemory::SharedMemory(const std::wstring& name, const std::size_t size, IWindowsApi& api) : m_api(api)
	{
		auto memory = m_api.CreateSharedMemory(name, size);

		auto errorCode = m_api.GetLastError();
		if (memory == NULL)
		{
			auto error = std::format("Error while creating shared memory. Error: {}", errorCode);
			throw std::runtime_error(error);
		}
		else if (errorCode == ERROR_ALREADY_EXISTS)
		{
			m_api.CloseHandle(memory);
			throw std::runtime_error("Object with specified name already exists.");
		}

		auto address = m_api.MapView(memory);

		if (address == NULL)
		{
			auto error = std::format("Error while mapping shared memory. Error: {}", m_api.GetLastError());
			m_api.CloseHandle(memory);
			throw std::runtime_error(error);
		}

		m_memory = memory;
		m_baseAddress = address;
		m_name = std::wstring(name);
		m_size = size;
	}

	SharedMemory::~SharedMemory()
	{
		m_api.UnmapView(m_baseAddress);
		m_api.CloseHandle(m_memory);
	}
}