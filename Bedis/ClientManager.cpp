#include "ClientManager.h"

void ClientManager::Listen()
{
	std::cout << "Starting to listen..." << std::endl;

	while (true)
	{
		try
		{
			m_registrationPipe.Listen();

			auto response = Register();

			m_registrationPipe.Write(response.data());

			m_registrationPipe.Flush();
			m_registrationPipe.Disconnect();
		}
		catch (const std::runtime_error& ex)
		{
			std::cout << ex.what() << std::endl;
		}
	}
}

std::wstring ClientManager::Register()
{


	return std::wstring();
}
