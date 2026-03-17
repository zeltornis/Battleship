#pragma once
#include <random>
#include <assert.h>

class RandomEngine
{
public:
	RandomEngine(unsigned int seed = std::random_device{}())
		: rnd(seed)
	{};

	int GetRandInt(int minInclusive, int maxInclusive) const
	{
		std::uniform_int_distribution<> dist(minInclusive, maxInclusive);
		return dist(rnd);
	}

	bool GetRandBool() const
	{
		std::uniform_int_distribution<> dist(0, 1);
		return dist(rnd) == 1;
	}
	
	template <typename T, std::size_t N>
	const T& ChooseRandom(const std::array<T, N>& arr) const
	{
		assert(!arr.empty());
		return arr.at(GetRandInt(0, N - 1));
	}

	template <typename T>
	const T& ChooseRandom(const std::vector<T>& vec) const
	{
		assert(!vec.empty());
		return vec.at(GetRandInt(0, static_cast<int>(vec.size()) - 1));
	}
	
private:
	mutable std::mt19937 rnd;
};

