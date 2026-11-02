#pragma once

#include <iostream>

#include <list>
#include <vector>
#include <string>
#include <utility>
#include <memory>

template <typename T>
class Dictionary
{
public:
	explicit Dictionary() : elementCount(0), tableSize(3)
	{
		table = std::vector<std::list<std::pair<std::string, std::shared_ptr<T>>>>(tableSize);
	}
	const T& get(const std::string_view key) const
	{
		auto it = find(key);

		return *it->second;
	}
	void add(std::string_view key, T value)
	{
		std::size_t idx = getIndex(key);
		auto it = find(key);
		if (it != table[idx].cend())
		{
			throw std::exception("Key already exists");
		}

		table[idx].push_back(std::pair<std::string, std::shared_ptr<T>>(key, std::make_shared<T>(value)));
		elementCount++;
	}
	void remove(const std::string_view key)
	{
		std::size_t idx = getIndex(key);

		auto removedCount = table[idx].remove_if([key](const auto& current) -> bool { return current.first == key; });

		if (removedCount == 1)
		{
			elementCount--;
		}
	}
	const std::size_t getElementCount() const
	{
		return elementCount;
	}
	const std::size_t getTableSize() const
	{
		return tableSize;
	}
	

	// Helper method
	void print()
	{
		for (std::size_t i = 0; i < tableSize; i++)
		{
			for (auto& y : table[i])
			{
				std::cout << "[ " << y.first << ", " << *(y.second) << "] ";
 			}

			if (table[i].size() != 0) std::cout << std::endl;
		}
	}
private:
	std::size_t elementCount;
	std::size_t tableSize;
	std::vector<std::list<std::pair<std::string, std::shared_ptr<T>>>> table;
	auto find(const std::string_view key) const
	{
		std::size_t idx = getIndex(key);
		auto it = std::find_if(table[idx].cbegin(), table[idx].cend(), [key](const auto& current) -> bool { return current.first == key; });

		return it;
	}
	void resize()
	{
		double loadFactor = elementCount / tableSize;

		if (loadFactor < 0.25)
		{
			resize(tableSize / 2);
		}
		else if (loadFactor > 0.75)
		{
			resize(tableSize * 2);
		}
	}
	void resize(std::size_t size)
	{

	}

	// Generic FNV-1a hash implementation
	std::size_t getIndex(const std::string_view key) const
	{
		uint32_t hash = 2166136261u;

		for (auto& c : key)
		{
			hash ^= c;
			hash *= 16777619u;
		}

		return hash % tableSize;
	}
};