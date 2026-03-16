#pragma once
#include <random>

class RandomEngine
{
public:
	RandomEngine(unsigned int seed = std::random_device{}())
		: rnd(seed)
	{
	};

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
		return arr.at(GetRandInt(0, N - 1));
	}

	template <typename T>
	const T& ChooseRandom(const std::vector<T>& vec) const
	{
		return vec.at(GetRandInt(0, vec.size() - 1));
	}
	
private:
	mutable std::mt19937 rnd;
};

