#include "pch.h"

#include "ClientManager.h"
#include "MemoryManager.h"
#include "WindowsApiMock.h"
#include <string>

namespace Bedis::Core::Managers::Tests
{
	class ClientManagerTest : public testing::Test
	{
	protected:
		std::size_t m_size = 100;
		WindowsApiMock m_apiMock = WindowsApiMock();
		MemoryManager m_memory = MemoryManager(m_size, m_apiMock);
		ClientManager m_manager = ClientManager(m_memory);
	};

	TEST_F(ClientManagerTest, CreateClientThrowsIfNameAlreadyExists)
	{
		// Arrange
		m_manager.CreateClient(1);

		// Act & Assert
		ASSERT_THROW(m_manager.CreateClient(1), std::runtime_error);
	}

	TEST_F(ClientManagerTest, CreatesReturnsPointerToNewClient)
	{
		// Arrange
		auto name = 1;

		// Act
		auto client = m_manager.CreateClient(name);

		// Assert
		EXPECT_EQ(client->GetId(), name);
		EXPECT_EQ(client->GetMemoryName(), std::to_wstring(name));
	}

	TEST_F(ClientManagerTest, GetClientThrowsIfNameDoesntExist)
	{
		// Arrange, Act & Assert
		ASSERT_THROW(m_manager.GetClient(1), std::runtime_error);
	}

	TEST_F(ClientManagerTest, GetClientReturnsPointerToCorrectClienty)
	{
		// Arrange
		auto id = 1;
		auto client = m_manager.CreateClient(id);

		// Act
		auto result = m_manager.GetClient(id);

		// Assert
		EXPECT_EQ(result, client);
	}

	TEST_F(ClientManagerTest, DeleteClientErasesClient)
	{
		// Arrange
		auto id = 1;
		auto client = m_manager.CreateClient(id);
		ASSERT_EQ(m_manager.GetClient(id), client);

		// Act
		m_manager.DeleteClient(id);

		// Assert
		ASSERT_THROW(m_manager.GetClient(id), std::runtime_error);
	}
}