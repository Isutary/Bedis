#include "pch.h"

#include <gtest/gtest.h>

#include "MemoryManager.h"
#include "WindowsApiMock.h"

namespace Bedis::Core::Managers::Tests
{
	class MemoryManagerTest : public testing::Test
	{
	protected:
		std::size_t m_size = 100;
		WindowsApiMock m_apiMock = WindowsApiMock();
		MemoryManager m_manager = MemoryManager(m_size, m_apiMock);
	};

	TEST_F(MemoryManagerTest, CreatedWithCorrectValues)
	{
		// Arrange, Act & Assert
		EXPECT_EQ(m_manager.GetDatabase().GetName(), L"database");
		EXPECT_EQ(m_manager.GetDatabase().GetSize(), m_size);
	}

	TEST_F(MemoryManagerTest, CreateMemoryThrowsIfNameAlreadyExists)
	{
		// Arrange
		m_manager.CreateMemory(L"1", m_size);

		// Act & Assert
		ASSERT_THROW(m_manager.CreateMemory(L"1", m_size), std::runtime_error);
	}

	TEST_F(MemoryManagerTest, CreatesReturnsPointerToNewMemory)
	{
		// Arrange
		auto name = L"UnitTest";

		// Act
		auto memory = m_manager.CreateMemory(name, m_size);

		// Assert
		EXPECT_EQ(memory->GetHandle(), m_apiMock.GetMemoryHandle());
		EXPECT_EQ(memory->GetBaseAddress(), m_apiMock.GetBaseAddress());
		EXPECT_EQ(memory->GetName(), name);
		EXPECT_EQ(memory->GetSize(), m_size);
	}

	TEST_F(MemoryManagerTest, GetMemoryThrowsIfNameDoesntExist)
	{
		// Arrange, Act & Assert
		ASSERT_THROW(m_manager.GetMemory(L"1"), std::runtime_error);
	}
	
	TEST_F(MemoryManagerTest, GetMemoryReturnsPointerToCorrectMemory)
	{
		// Arrange
		auto name = L"UnitTest";
		auto memory = m_manager.CreateMemory(name, m_size);

		// Act
		auto result = m_manager.GetMemory(name);

		// Assert
		EXPECT_EQ(result, memory);
	}

	TEST_F(MemoryManagerTest, DeleteMemoryErasesMemory)
	{
		// Arrange
		auto name = L"UnitTest";
		auto memory = m_manager.CreateMemory(name, m_size);
		ASSERT_EQ(m_manager.GetMemory(name), memory);

		// Act
		m_manager.DeleteMemory(name);

		// Assert
		ASSERT_THROW(m_manager.GetMemory(name), std::runtime_error);
	}
}
