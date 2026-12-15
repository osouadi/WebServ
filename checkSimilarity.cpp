#include "blue_prints.hpp"

void	checkSimilarity(vector<int> v1, vector<int> v2)
{
	size_t	j;
	size_t	i;

	j = 0;
	while (j < v1.size())
	{
		i = j + 1;
		while (i < v1.size())
		{
			if ((v1[j] == v1[i]) && (v2[j] == v2[i]))
				throw runtime_error("There are similarities");
			i++;
		}
		j++;
	}
}

void	checkSimilarity(vector<Block>& blocks, string& wayPoint)
{
	size_t	i = 0;

	while (i < blocks.size())
	{
		if (blocks[i].wayPoint == wayPoint)
			throw runtime_error("There are similarities");
		i++;
	}
}

void	checkSimilarity(vector<string> &values)
{
	size_t	i = 0;

	while (i < values.size())
	{
		size_t	j = i + 1;
		while (j < values.size())
		{
			if (values[i] == values[j])
				throw runtime_error("There are similarities");
			j++;
		}
		i++;
	}
}

void	checkSimilarity(string& key, map<string, string>& m)
{
	if (m.find(key) != m.end())
		throw runtime_error("There are similarities in key");
}

void	checkSimilarity(int& key, map<int, string>& m)
{
	if (m.find(key) != m.end())
		throw runtime_error("There are similarities in key");
}