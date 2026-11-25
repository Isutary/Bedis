#pragma once

#include "pch.h"

namespace Bedis::Models
{
	class RegistrationPipe
	{
	public:
		RegistrationPipe();
		RegistrationPipe(const RegistrationPipe& other) = delete;
		RegistrationPipe(RegistrationPipe&& other) noexcept;
		RegistrationPipe& operator=(const RegistrationPipe& other) = delete;
		RegistrationPipe& operator=(RegistrationPipe&& other) = delete;
		~RegistrationPipe();
		void Listen();
		void Write(const wchar_t* message) const;
		void Flush() const;
		void Disconnect();
		const unsigned long GetClientId() const { return m_clientId; }
	private:
		HANDLE m_pipe = nullptr;
		unsigned long m_clientId = 0;
	};
}