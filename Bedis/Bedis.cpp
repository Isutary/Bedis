#include <iostream>

#include "Dictionary.h"
#include "RegistrationPipe.h"
#include "ClientManager.h"
#include "SharedMemory.h"

int main()
{
	using MemoryManager = Bedis::Core::Managers::MemoryManager;
	using ClientManager = Bedis::Core::Managers::ClientManager;
	using RegistrationPipe = Bedis::Core::Models::RegistrationPipe;


	auto memoryManager = MemoryManager();
	auto clientManager = ClientManager(memoryManager);
	auto registrationPipe = RegistrationPipe();

	while (true)
	{
		try
		{
			std::cout << "Listening..." << std::endl;
			registrationPipe.Listen();

			auto* client = clientManager.CreateClient(registrationPipe.GetClientId());

			registrationPipe.Write(client->GetMemoryName().data());

			std::cout << "Client '" << client->GetId() << "' connected!" << std::endl << std::endl;

			registrationPipe.Flush();
			registrationPipe.Disconnect();
		}
		catch (const std::runtime_error& ex)
		{
			std::cout << ex.what() << std::endl;
		}
	}

	return 0;
}
