#pragma once

#include "pch.h"
#include "RegistrationPipe.h"
#include "Client.h"

class ClientManager
{
public:
	ClientManager(RegistrationPipe&& registrationPipe) : m_registrationPipe(std::move(registrationPipe)) {}
	void Listen();
private:
	RegistrationPipe m_registrationPipe;
	std::vector<Client> m_clients;
	std::wstring Register();
};