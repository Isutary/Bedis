#include "pch.h"

#include <format>
#include <stdexcept>
#include <Windows.h>

#include "IWindowsApi.h"
#include "RegistrationPipe.h"
#include <string>

namespace Bedis::Core::Models
{

	RegistrationPipe::RegistrationPipe(IWindowsApi& api) : m_api(api)
	{
		auto pipe = m_api.CreateRegistrationPipe();

		if (pipe == INVALID_HANDLE_VALUE)
		{
			auto error = std::format("Error while creating registration pipe. Error: {}", m_api.GetLastError());
			throw std::runtime_error(error);
		}

		m_pipe = pipe;
		m_clientId = 0;
	}

	RegistrationPipe::RegistrationPipe(RegistrationPipe&& other) noexcept : m_api(other.m_api), m_pipe(other.m_pipe), m_clientId(other.m_clientId)
	{
		other.m_pipe = nullptr;
	}

	RegistrationPipe::~RegistrationPipe()
	{
		if (m_pipe != nullptr)
		{
			Flush();
			Disconnect();
			m_api.CloseHandle(m_pipe);
		}
	}

	void RegistrationPipe::Listen()
	{
		auto connected = m_api.WaitForClientConnection(m_pipe);

		if (!connected)
		{
			auto error = std::format("Error while connecting to registration pipe. Error: {}", m_api.GetLastError());
			throw std::runtime_error(error);
		}

		if (!m_api.GetPipeClientProcessId(m_pipe, &m_clientId))
		{
			auto error = std::format("Error while reading connected client's PID. Error: {}", m_api.GetLastError());
			Disconnect();
			throw std::runtime_error(error);
		}
	}

	void RegistrationPipe::Write(const std::wstring& message) const
	{
		auto success = m_api.WriteFile(m_pipe, message);

		if (!success)
		{
			auto error = std::format("Error while writing to registration pipe. Error: {}", m_api.GetLastError());
			throw std::runtime_error(error);
		}
	}

	void RegistrationPipe::Flush() const noexcept
	{
		m_api.FlushBuffers(m_pipe);
	}

	void RegistrationPipe::Disconnect() noexcept
	{
		m_api.DisconnectPipe(m_pipe);
		m_clientId = 0;
	}
}