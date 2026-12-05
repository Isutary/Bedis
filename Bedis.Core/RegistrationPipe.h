#pragma once

#include <string>
#include <Windows.h>

#include "IWindowsApi.h"

namespace Bedis::Core::Models
{
	class RegistrationPipe
	{
	public:
		RegistrationPipe(IWindowsApi& api = GetDefaultApi());
		RegistrationPipe(const RegistrationPipe& other) = delete;
		RegistrationPipe(RegistrationPipe&& other) noexcept;
		RegistrationPipe& operator=(const RegistrationPipe& other) = delete;
		RegistrationPipe& operator=(RegistrationPipe&& other) = delete;
		~RegistrationPipe();
		void Listen();
		void Write(const std::wstring& message) const;
		void Flush() const noexcept;
		void Disconnect() noexcept;
		const unsigned long GetClientId() const { return m_clientId; }
	private:
		IWindowsApi& m_api;
		HANDLE m_pipe;
		unsigned long m_clientId;
	};
}