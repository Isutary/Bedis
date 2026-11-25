#include "pch.h"
#include <conio.h>

#include "Dictionary.h"
#include "RegistrationPipe.h"
#include "ClientManager.h"
#include "SharedMemory.h"

int main()
{
	using MemoryManager = Bedis::Managers::MemoryManager;
	using ClientManager = Bedis::Managers::ClientManager;
	using RegistrationPipe = Bedis::Models::RegistrationPipe;

	std::cout << "Server starting up..." << std::endl;

	auto memoryManager = MemoryManager();
	auto clientManager = ClientManager(memoryManager);
	auto registrationPipe = RegistrationPipe();

	while (true)
	{
		try
		{
			registrationPipe.Listen();

			clientManager.CreateClient(registrationPipe.GetClientId());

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
