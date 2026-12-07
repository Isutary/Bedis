#include "pch.h"

#include <gtest/gtest.h>

#include "Dictionary.h"

namespace Bedis::Core::Tests
{
	class DictionaryTest : public testing::Test
	{
	protected:
		Dictionary<int> m_dictionary = Dictionary<int>();
	};

	TEST_F(DictionaryTest, CreatedEmpty)
	{
		// Arrange, Act & Assert
		EXPECT_EQ(m_dictionary.getElementCount(), 0) << "Dictionary should be empty upon creation.";
	}

	TEST_F(DictionaryTest, CreatedWithCorrectValues)
	{
		// Arrange
		auto dictionary = Dictionary<int>(10);

		// Act
		auto result = dictionary.getTableSize();

		// Assert
		EXPECT_EQ(result, 10) << "Table size should equal minimum size upon creation.";
		EXPECT_EQ(dictionary.getElementCount(), 0) << "Dictionary should be empty upon creation.";
	}

	TEST_F(DictionaryTest, AddReturnsTrueIfAddedAndUpdatesElementCount)
	{
		// Arrange
		m_dictionary.add("1", 11);
		ASSERT_EQ(m_dictionary.getElementCount(), 1);

		// Act
		auto result = m_dictionary.add("2", 22);

		// Assert
		EXPECT_TRUE(result) << "Successful addition should return true.";
		EXPECT_EQ(2, m_dictionary.getElementCount()) << "Successful addition should increase element count.";
	}

	TEST_F(DictionaryTest, AddReturnsFalseIfNotAddedAndDoesNotUpdateElementCount)
	{
		// Arrange
		m_dictionary.add("1", 11);
		ASSERT_EQ(m_dictionary.getElementCount(), 1);

		// Act
		auto result = m_dictionary.add("1", 99);

		// Assert
		EXPECT_FALSE(result) << "Unsuccessful addition should return false.";
		EXPECT_EQ(1, m_dictionary.getElementCount()) << "Unsuccessful addition should not update element count.";
	}

	TEST_F(DictionaryTest, ExistsReturnsTrueIfFound)
	{
		// Arrange
		m_dictionary.add("1", 11);

		// Act
		auto result = m_dictionary.exists("1");

		EXPECT_TRUE(result) << "Exists should return true if key exists.";
	}

	TEST_F(DictionaryTest, ExistsReturnsFalseIfNotFound)
	{
		// Arrange & Act
		auto result = m_dictionary.exists("1");

		EXPECT_FALSE(result) << "Exists should return false if key doesn't exist.";
	}

	TEST_F(DictionaryTest, GetReturnsIfFound)
	{
		// Arrange
		constexpr int value = 11;
		m_dictionary.add("1", value);

		// Act
		auto result = m_dictionary.get("1");

		// Assert
		EXPECT_EQ(*result, value) << "Value returned should be equal to value stored.";
	}

	TEST_F(DictionaryTest, GetThrowsIfNotFound)
	{
		// Arrange & Act
		auto result = m_dictionary.get("1");

		// Assert
		EXPECT_EQ(result, nullptr) << "Non-existent key should return nullptr.";
	}

	TEST_F(DictionaryTest, RemoveReturnsTrueIfRemovedAndUpdatesElementCount)
	{
		// Arrange
		m_dictionary.add("1", 11);
		ASSERT_EQ(m_dictionary.getElementCount(), 1);

		// Act
		auto result = m_dictionary.remove("1");

		// Assert
		EXPECT_TRUE(result) << "Successful removal should return true.";
		EXPECT_EQ(0, m_dictionary.getElementCount()) << "Successful removal should decrease element count.";
	}

	TEST_F(DictionaryTest, RemoveReturnsFalseIfNotRemovedAndDoesNotUpdateElementCount)
	{
		// Arrange
		m_dictionary.add("2", 22);
		ASSERT_EQ(m_dictionary.getElementCount(), 1);

		// Act
		auto result = m_dictionary.remove("1");

		// Assert
		EXPECT_FALSE(result) << "Unsuccessful removal should return false.";
		EXPECT_EQ(1, m_dictionary.getElementCount()) << "Unsuccessful removal should not update element count.";
	}

	TEST_F(DictionaryTest, GetElementCountReturnsCorrectCount)
	{
		// Arrange
		m_dictionary.add("1", 11);
		m_dictionary.add("2", 22);

		// Act
		auto result = m_dictionary.getElementCount();

		// Assert
		EXPECT_EQ(2, m_dictionary.getElementCount()) << "Element count should equal number of elements.";
	}

	TEST_F(DictionaryTest, TableGrowsWhenOverloaded)
	{
		// Arrange
		constexpr int defaultTableSize = 3;
		ASSERT_EQ(m_dictionary.getTableSize(), defaultTableSize) << "Default table size should be " + defaultTableSize;
		m_dictionary.add("1", 11);
		m_dictionary.add("2", 22);
		ASSERT_EQ(m_dictionary.getTableSize(), defaultTableSize) << "Table should not be overloaded yet.";

		// Act
		m_dictionary.add("3", 33);

		// Assert
		EXPECT_GT(m_dictionary.getTableSize(), defaultTableSize) << "Table size should have increased.";
		ASSERT_EQ(m_dictionary.getElementCount(), 3) << "Element count should equal number of elements.";
		EXPECT_EQ(*m_dictionary.get("1"), 11) << "Key-value pairs should remain the same.";
		EXPECT_EQ(*m_dictionary.get("2"), 22) << "Key-value pairs should remain the same.";
		EXPECT_EQ(*m_dictionary.get("3"), 33) << "Key-value pairs should remain the same.";
	}

	TEST_F(DictionaryTest, TableShrinksWhenUnderloaded)
	{
		// Arrange
		constexpr int defaultTableSize = 5;
		auto dictionary = Dictionary<int>(defaultTableSize);
		dictionary.add("1", 11);
		dictionary.add("2", 22);
		dictionary.add("3", 33);
		dictionary.add("4", 44);
		dictionary.add("5", 55);
		dictionary.add("6", 66);
		auto initialTableSize = dictionary.getTableSize();
		ASSERT_GT(initialTableSize, defaultTableSize) << "Table size should have increased.";
		ASSERT_EQ(dictionary.getElementCount(), 6) << "Element count should equal number of elements.";

		// Act
		dictionary.remove("1");
		dictionary.remove("2");
		dictionary.remove("3");
		dictionary.remove("4");

		// Assert
		EXPECT_LT(dictionary.getTableSize(), initialTableSize) << "Table size should have decreased.";
		ASSERT_EQ(dictionary.getElementCount(), 2) << "Element count should equal number of elements.";
		EXPECT_EQ(*dictionary.get("5"), 55) << "Key-value pairs should remain the same.";
		EXPECT_EQ(*dictionary.get("6"), 66) << "Key-value pairs should remain the same.";
	}
}
