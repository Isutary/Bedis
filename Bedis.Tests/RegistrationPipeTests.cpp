#include "pch.h"

#include <stdexcept>
#include <string>
#include <utility>
#include <Windows.h>

#include <gmock/gmock-actions.h>
#include <gmock/gmock-matchers.h>
#include <gmock/gmock-spec-builders.h>
#include <gtest/gtest.h>

#include "RegistrationPipe.h"
#include "WindowsApiMock.h"

namespace Bedis::Core::Models::Test
{
	class RegistrationPipeTest : public testing::Test
	{
	protected:
		WindowsApiMock m_apiMock = WindowsApiMock();
		RegistrationPipe m_pipe = RegistrationPipe(m_apiMock);
	};

	TEST_F(RegistrationPipeTest, CreateThrowsIfCantCreatePipe)
	{
		// Arrange
		HANDLE hPipe = INVALID_HANDLE_VALUE;
		EXPECT_CALL(m_apiMock, CreateRegistrationPipe()).Times(1).WillOnce(testing::Return(hPipe));

		// Act & Assert
		ASSERT_THROW(RegistrationPipe{ m_apiMock }, std::runtime_error);
	}

	TEST_F(RegistrationPipeTest, MoveTransfersOwnership)
	{
		// Arrange
		EXPECT_CALL(m_apiMock, FlushBuffers(m_apiMock.GetPipeHandle())).Times(1);
		EXPECT_CALL(m_apiMock, DisconnectPipe(m_apiMock.GetPipeHandle())).Times(1);
		EXPECT_CALL(m_apiMock, CloseHandle(m_apiMock.GetPipeHandle())).Times(1);

		// Act & Assert
		auto pipe{ std::move(m_pipe) };
	}

	TEST_F(RegistrationPipeTest, ListenThrowsIfClientConnectionFails)
	{
		// Arrange
		EXPECT_CALL(m_apiMock, WaitForClientConnection(m_apiMock.GetPipeHandle())).Times(1).WillOnce(testing::Return(FALSE));

		// Act & Assert
		ASSERT_THROW(m_pipe.Listen(), std::runtime_error);
	}

	TEST_F(RegistrationPipeTest, ListenThrowsIfCantGetClientId)
	{
		// Arrange
		EXPECT_CALL(m_apiMock, GetPipeClientProcessId(m_apiMock.GetPipeHandle(), testing::NotNull()))
			.Times(1)
			.WillOnce(testing::DoAll(testing::SetArgPointee<1>(0UL), testing::Return(FALSE)));
		EXPECT_CALL(m_apiMock, DisconnectPipe(m_apiMock.GetPipeHandle())).Times(2);

		// Act & Assert
		ASSERT_THROW(m_pipe.Listen(), std::runtime_error);
	}

	TEST_F(RegistrationPipeTest, ListenDoesntThrowOnSuccess)
	{
		// Arrange
		testing::InSequence sequence;
		EXPECT_CALL(m_apiMock, WaitForClientConnection(m_apiMock.GetPipeHandle())).Times(1);
		EXPECT_CALL(m_apiMock, GetPipeClientProcessId(m_apiMock.GetPipeHandle(), testing::NotNull())).Times(1);

		// Act & Assert
		ASSERT_NO_THROW(m_pipe.Listen());
	}

	TEST_F(RegistrationPipeTest, WriteThrowsIfWriteFails)
	{
		// Arrange
		auto message = std::wstring(L"TestMessage");
		EXPECT_CALL(m_apiMock, WriteFile(m_apiMock.GetPipeHandle(), message)).Times(1).WillOnce(testing::Return(FALSE));

		// Act & Assert
		ASSERT_THROW(m_pipe.Write(message), std::runtime_error);
	}

	TEST_F(RegistrationPipeTest, WriteDoesntThrowOnSuccess)
	{
		// Arrange
		auto message = std::wstring(L"TestMessage");
		EXPECT_CALL(m_apiMock, WriteFile(m_apiMock.GetPipeHandle(), message)).Times(1);

		// Act & Assert
		ASSERT_NO_THROW(m_pipe.Write(message));
	}

	TEST_F(RegistrationPipeTest, FlushCallsFlushBuffer)
	{
		// Arrange
		EXPECT_CALL(m_apiMock, FlushBuffers(m_apiMock.GetPipeHandle())).Times(2);

		// Act & Assert
		m_pipe.Flush();
	}

	TEST_F(RegistrationPipeTest, DisconnectCallsDisconnectPipe)
	{
		// Arrange
		EXPECT_CALL(m_apiMock, DisconnectPipe(m_apiMock.GetPipeHandle())).Times(2);

		// Act & Assert
		m_pipe.Disconnect();
	}

	TEST_F(RegistrationPipeTest, DestructorCleansUp)
	{
		// Arrange, Act & Assert
		testing::InSequence sequence;
		EXPECT_CALL(m_apiMock, FlushBuffers(m_apiMock.GetPipeHandle())).Times(1);
		EXPECT_CALL(m_apiMock, DisconnectPipe(m_apiMock.GetPipeHandle())).Times(1);
		EXPECT_CALL(m_apiMock, CloseHandle(m_apiMock.GetPipeHandle())).Times(1);
	}
}