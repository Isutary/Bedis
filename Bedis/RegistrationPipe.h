#pragma once

#include "pch.h"

constexpr const wchar_t* PipeName = L"\\\\.\\pipe\\bedis_registration";
constexpr unsigned long OutBufferSize = 512;
constexpr unsigned long InBufferSize = 0;

class RegistrationPipe
{
public:
	RegistrationPipe()
	{
		auto result = CreateNamedPipe(
			PipeName,
			PIPE_ACCESS_OUTBOUND | FILE_FLAG_FIRST_PIPE_INSTANCE,
			PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT,
			PIPE_UNLIMITED_INSTANCES,
			OutBufferSize,
			InBufferSize,
			NULL,
			NULL
		);

		if (result == INVALID_HANDLE_VALUE)
		{
			auto error = std::format("Error while creating registration pipe. Error: {}", GetLastError());
			throw std::runtime_error(error);
		}

		m_pipe = result;
	}
	void AwaitConnection()
	{
		auto connected = ConnectNamedPipe(m_pipe, NULL);
		std::cout << "Client connected" << std::endl;
		if (!connected)
		{
			auto error = std::format("Error while connecting to registration pipe. Error: {}", GetLastError());
			throw std::runtime_error(error);
		}

		Write(L"Server -> Client");
	}
	void Write(const wchar_t* message) const
	{
		unsigned long size = (std::wcslen(message) + 1) * sizeof(wchar_t);
		auto success = WriteFile(
			m_pipe,
			message,
			size,
			NULL,
			NULL
		);

		if (!success)
		{
			auto error = std::format("Error while writing to registration pipe. Error: {}", GetLastError());
			throw std::runtime_error(error);
		}
	}
	void Flush() const
	{
		FlushFileBuffers(m_pipe);
	}
	void Disconnect() const
	{
		DisconnectNamedPipe(m_pipe);
	}
private:
	HANDLE m_pipe = nullptr;
};