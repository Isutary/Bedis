#include "pch.h"
#include <conio.h>

#include "Dictionary.h"
#include "RegistrationPipe.h"
#include "SharedMemory.h"

int main()
{
	std::cout << "Running..." << std::endl;

	//auto regPipe = RegistrationPipe();
	auto sharedMemory = SharedMemory(L"Test123", 65536);

	try
	{
		//regPipe.Listen();

		auto baseAddress = sharedMemory.GetBaseAddress();
		void* p = new (baseAddress) int(999);

		std::cout << "Number is: " << *reinterpret_cast<int*>(baseAddress) << std::endl;
	}
	catch(const std::runtime_error& ex)
	{
		std::cout << ex.what();
	}


	auto _ = _getch();
	std::cout << "Finished" << std::endl;

	return 0;
}
