#include "pch.h"

#include "string"

#include <gmock/gmock-actions.h>
#include <gmock/gmock-matchers.h>
#include <gmock/gmock-spec-builders.h>

#include "SharedMemory.h"
#include "WindowsApiMock.h"
#include <stdexcept>

namespace Bedis::Core::Models::Tests
{
	class SharedMemoryTest : public testing::Test
	{
	protected:
		WindowsApiMock m_apiMock = WindowsApiMock();
		std::wstring m_name = L"UnitTest";
		std::size_t m_size = 100;
	};

	TEST_F(SharedMemoryTest, ThrowsIfCantCreateFileMapping)
	{
		// Arrange
		HANDLE hMemory = NULL;
		EXPECT_CALL(m_apiMock, CreateSharedMemory(m_name, m_size)).Times(1).WillOnce(testing::Return(hMemory));

		// Act & Assert
		ASSERT_THROW(SharedMemory(m_name, m_size, m_apiMock), std::runtime_error);
	}

	TEST_F(SharedMemoryTest, ThrowsIfMemoryWithSameNameAlreadyExists)
	{
		// Arrange
		EXPECT_CALL(m_apiMock, GetLastError()).Times(1).WillOnce(testing::Return(ERROR_ALREADY_EXISTS));
		EXPECT_CALL(m_apiMock, CloseHandle(m_apiMock.GetMemoryHandle())).Times(1);

		// Act & Assert
		ASSERT_THROW(SharedMemory(m_name, m_size, m_apiMock), std::runtime_error);
	}

	TEST_F(SharedMemoryTest, ThrowsIfMappingFails)
	{
		// Arrange
		HANDLE hMemory = NULL;
		EXPECT_CALL(m_apiMock, MapView(testing::_)).Times(1).WillOnce(testing::Return(hMemory));
		EXPECT_CALL(m_apiMock, CloseHandle(m_apiMock.GetMemoryHandle())).Times(1);

		// Act & Assert
		ASSERT_THROW(SharedMemory(m_name, m_size, m_apiMock), std::runtime_error);
	}

	TEST_F(SharedMemoryTest, CreatedWithCorrectValues)
	{
		// Arrange & Act
		auto memory = SharedMemory(m_name, m_size, m_apiMock);

		// Act & Arrange
		EXPECT_EQ(memory.GetHandle(), m_apiMock.GetMemoryHandle());
		EXPECT_EQ(memory.GetBaseAddress(), m_apiMock.GetBaseAddress());
		EXPECT_EQ(memory.GetName(), m_name);
		EXPECT_EQ(memory.GetSize(), m_size);
	}
}