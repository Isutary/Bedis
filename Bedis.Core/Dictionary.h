#pragma once

#include <list>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace Bedis::Core
{
	template <typename T>
	class Dictionary
	{
	private:
		using Pair = std::pair<std::string, std::shared_ptr<T>>;
		using List = std::list<Pair>;
		using Table = std::vector<List>;
	public:
		explicit Dictionary(std::size_t minTableSize = 3) : m_elementCount(0), m_minTableSize(minTableSize), m_tableSize(minTableSize)
		{
			m_table = Table(m_tableSize);
		}
		bool exists(const std::string_view key) const
		{
			auto idx = getIndex(key);
			auto it = find(key, idx);

			return it != m_table[idx].cend();
		}
		std::shared_ptr<T> get(const std::string_view key) const
		{
			auto idx = getIndex(key);
			auto it = find(key, idx);
			if (it == m_table[idx].cend())
			{
				return nullptr;
			}

			return it->second;
		}
		bool add(const std::string_view key, T value)
		{
			auto idx = getIndex(key);
			auto it = find(key, idx);
			if (it != m_table[idx].cend())
			{
				return false;
			}

			m_table[idx].push_back(Pair(key, std::make_shared<T>(value)));

			m_elementCount++;
			resize();

			return true;
		}
		bool remove(const std::string_view key)
		{
			auto idx = getIndex(key);

			auto removedCount = m_table[idx].remove_if([key](const auto& current) -> bool { return current.first == key; });
			if (removedCount == 0)
			{

				return false;
			}

			m_elementCount--;
			resize();

			return true;
		}
		const std::size_t getElementCount() const
		{
			return m_elementCount;
		}
		const std::size_t getTableSize() const
		{
			return m_tableSize;
		}

		// Helper method
		void print()
		{
			for (std::size_t i = 0; i < m_tableSize; i++)
			{
				for (auto& y : m_table[i])
				{
					std::cout << "[" << y.first << ", " << *(y.second) << "] ";
				}

				if (m_table[i].size() != 0) std::cout << std::endl;
			}
		}
	private:
		std::size_t m_elementCount;
		std::size_t m_minTableSize;
		std::size_t m_tableSize;
		Table m_table;
		auto find(const std::string_view key, const std::size_t idx) const
		{
			auto it = std::find_if(m_table[idx].cbegin(), m_table[idx].cend(), [key](const auto& current) -> bool { return current.first == key; });

			return it;
		}
		void resize()
		{
			double loadFactor = m_elementCount / static_cast<double>(m_tableSize);

			if (loadFactor < 0.25 && m_tableSize / 2 >= m_minTableSize)
			{
				resize(m_tableSize / 2);
			}
			else if (loadFactor > 0.75)
			{
				resize(m_tableSize * 2);
			}
		}
		void resize(const std::size_t newSize)
		{
			auto newTable = Table(newSize);

			for (auto& bucket : m_table)
			{
				auto it = bucket.begin();
				while (it != bucket.end())
				{
					auto current = it++;

					auto idx = hash(current->first) % newSize;
					newTable[idx].splice(newTable[idx].cbegin(), bucket, current);
				}
			}

			m_table = std::move(newTable);
			m_tableSize = newSize;
		}
		std::size_t getIndex(const std::string_view key) const
		{
			return hash(key) % m_tableSize;
		}

		// Generic FNV-1a hash implementation
		std::size_t hash(const std::string_view key) const
		{
			uint32_t hash = 2166136261u;

			for (auto& c : key)
			{
				hash ^= c;
				hash *= 16777619u;
			}

			return hash;
		}
	};
}