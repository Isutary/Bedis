#include "pch.h"
#include <conio.h>

#include "Dictionary.h"
#include "RegistrationPipe.h"
#include "ClientManager.h"
#include "SharedMemory.h"

int main()
{
	std::cout << "Server starting up..." << std::endl;

	auto regPipe = RegistrationPipe();
	auto clientManager = ClientManager(std::move(regPipe));

	clientManager.Listen();

	return 0;
}
