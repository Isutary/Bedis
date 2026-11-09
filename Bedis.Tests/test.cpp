#include "pch.h"

namespace Bedis
{
	class DictionaryTest : public testing::Test
	{
	protected:
		Dictionary<int> m_dictionary;
		DictionaryTest() : m_dictionary(Dictionary<int>()) 
		{
		}
		void checkElementCount(std::size_t expectedCount)
		{
			EXPECT_EQ(expectedCount, m_dictionary.getElementCount());
		}
	};

	TEST_F(DictionaryTest, CreatedEmpty)
	{
		// Arrange, Act & Assert
		EXPECT_EQ(m_dictionary.getElementCount(), 0);
	}


	TEST_F(DictionaryTest, AddSuccessReturnsTrue)
	{
		// Arrange & Act
		auto result = m_dictionary.add("1", 11);

		// Assert
		EXPECT_TRUE(result);
		checkElementCount(1);
	}

	TEST_F(DictionaryTest, AddFailReturnsFalse)
	{
		// Arrange
		m_dictionary.add("1", 11);

		// Act
		auto result = m_dictionary.add("1", 99);

		// Assert
		EXPECT_FALSE(result);
		checkElementCount(1);
	}

	TEST_F(DictionaryTest, ExistsFindsReturnsTrue)
	{
		// Arrange
		m_dictionary.add("1", 11);

		// Act
		auto result = m_dictionary.exists("1");

		EXPECT_TRUE(result);
	}

	TEST_F(DictionaryTest, ExistsDoesNotFindReturnsFalse)
	{
		// Arrange & Act
		auto result = m_dictionary.exists("1");

		EXPECT_FALSE(result);
	}

	TEST_F(DictionaryTest, GetSuccess)
	{
		// Arrange
		m_dictionary.add("1", 11);

		// Act
		auto& result = m_dictionary.get("1");

		// Assert
		EXPECT_EQ(result, 11);
	}
	
	TEST_F(DictionaryTest, GetFail)
	{
		// Arrange, Act & Assert
		EXPECT_ANY_THROW(m_dictionary.get("1"));
	}

	TEST_F(DictionaryTest, RemoveSuccess)
	{
		// Arrange
		m_dictionary.add("1", 11);

		// Act
		auto result = m_dictionary.remove("1");

		// Assert
		EXPECT_TRUE(result);
		checkElementCount(0);
	}

	TEST_F(DictionaryTest, RemoveFail)
	{
		// Arrange
		m_dictionary.add("2", 22);

		// Act
		auto result = m_dictionary.remove("1");

		// Assert
		EXPECT_FALSE(result);
		checkElementCount(1);
	}

	TEST_F(DictionaryTest, GetElementCountWorks)
	{
		// Arrange
		m_dictionary.add("1", 11);
		m_dictionary.add("2", 22);

		// Act & Assert
		auto result = m_dictionary.getElementCount();
	}
}
