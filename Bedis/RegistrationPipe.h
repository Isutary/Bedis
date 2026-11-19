#pragma once

#include "pch.h"

class RegistrationPipe
{
public:
	RegistrationPipe();
	~RegistrationPipe();
	void Listen();
	void Write(const wchar_t* message) const;
	void Flush() const;
	void Disconnect() const;
private:
	HANDLE m_pipe = nullptr;
};