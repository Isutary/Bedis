#include "RegistrationPipe.h"

namespace Bedis::Models
{
	constexpr const wchar_t* PipeName = L"\\\\.\\pipe\\bedis_registration";
	constexpr unsigned long OutBufferSize = 512;
	constexpr unsigned long InBufferSize = 0;

	RegistrationPipe::RegistrationPipe()
	{
		auto pipe = CreateNamedPipe(
			PipeName,
			PIPE_ACCESS_OUTBOUND | FILE_FLAG_FIRST_PIPE_INSTANCE,
			PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT,
			PIPE_UNLIMITED_INSTANCES,
			OutBufferSize,
			InBufferSize,
			NULL,
			NULL
		);

		if (pipe == INVALID_HANDLE_VALUE)
		{
			auto error = std::format("Error while creating registration pipe. Error: {}", GetLastError());
			throw std::runtime_error(error);
		}

		m_pipe = pipe;
	}

	RegistrationPipe::RegistrationPipe(RegistrationPipe&& other) noexcept
	{
		m_pipe = other.m_pipe;
		m_clientId = other.m_clientId;
		other.m_pipe = nullptr;
	}

	RegistrationPipe::~RegistrationPipe()
	{
		Flush();
		Disconnect();
		CloseHandle(m_pipe);
	}

	void RegistrationPipe::Listen()
	{
		auto connected = ConnectNamedPipe(m_pipe, NULL) ? TRUE : (GetLastError() == ERROR_PIPE_CONNECTED);

		if (!connected)
		{
			auto error = std::format("Error while connecting to registration pipe. Error: {}", GetLastError());
			throw std::runtime_error(error);
		}

		if (!GetNamedPipeClientProcessId(m_pipe, &m_clientId))
		{
			auto error = std::format("Error while reading connected client's PID. Error: {}", GetLastError());
			throw std::runtime_error(error);
		}
	}

	void RegistrationPipe::Write(const wchar_t* message) const
	{
		auto size = (std::wcslen(message) + 1) * sizeof(wchar_t);
		auto success = WriteFile(
			m_pipe,
			message,
			static_cast<DWORD>(size),
			NULL,
			NULL
		);

		if (!success)
		{
			auto error = std::format("Error while writing to registration pipe. Error: {}", GetLastError());
			throw std::runtime_error(error);
		}
	}

	void RegistrationPipe::Flush() const
	{
		FlushFileBuffers(m_pipe);
	}

	void RegistrationPipe::Disconnect()
	{
		DisconnectNamedPipe(m_pipe);
		m_clientId = 0;
	}
}