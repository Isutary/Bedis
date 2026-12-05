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
		SharedMemory m_sharedMemory = SharedMemory(m_name, m_size, m_apiMock);
	};

	TEST_F(SharedMemoryTest, CreateThrowsIfCantCreateFileMapping)
	{
		// Arrange
		auto apiMock = WindowsApiMock();
		HANDLE hMemory = NULL;
		EXPECT_CALL(apiMock, CreateSharedMemory(m_name, m_size)).Times(1).WillOnce(testing::Return(hMemory));

		// Act & Assert
		ASSERT_THROW(SharedMemory(m_name, m_size, apiMock), std::runtime_error);
	}

	TEST_F(SharedMemoryTest, CreateThrowsIfMemoryWithSameNameAlreadyExists)
	{
		// Arrange
		auto apiMock = WindowsApiMock();
		EXPECT_CALL(apiMock, GetLastError()).Times(1).WillOnce(testing::Return(ERROR_ALREADY_EXISTS));
		EXPECT_CALL(apiMock, CloseHandle(apiMock.GetMemoryHandle())).Times(1);

		// Act & Assert
		ASSERT_THROW(SharedMemory(m_name, m_size, apiMock), std::runtime_error);
	}

	TEST_F(SharedMemoryTest, CreateThrowsIfMappingFails)
	{
		// Arrange
		auto apiMock = WindowsApiMock();
		HANDLE hMemory = NULL;
		EXPECT_CALL(apiMock, MapView(apiMock.GetMemoryHandle())).Times(1).WillOnce(testing::Return(hMemory));
		EXPECT_CALL(apiMock, CloseHandle(apiMock.GetMemoryHandle())).Times(1);

		// Act & Assert
		ASSERT_THROW(SharedMemory(m_name, m_size, apiMock), std::runtime_error);
	}

	TEST_F(SharedMemoryTest, CreatedWithCorrectValues)
	{
		// Arrange & Act
		auto memory = SharedMemory(m_name, m_size, m_apiMock);

		// Assert
		EXPECT_EQ(memory.GetHandle(), m_apiMock.GetMemoryHandle());
		EXPECT_EQ(memory.GetBaseAddress(), m_apiMock.GetBaseAddress());
		EXPECT_EQ(memory.GetName(), m_name);
		EXPECT_EQ(memory.GetSize(), m_size);
	}

	TEST_F(SharedMemoryTest, DestructorCleansUp)
	{
		// Arrange, Act & Assert
		testing::InSequence sequence;
		EXPECT_CALL(m_apiMock, UnmapView(m_apiMock.GetBaseAddress())).Times(1);
		EXPECT_CALL(m_apiMock, CloseHandle(m_apiMock.GetMemoryHandle())).Times(1);
	}
}