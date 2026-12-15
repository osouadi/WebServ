#include "blue_prints.hpp"

void	Block::parseBlock(string& configFile, size_t& start, vector<string>& values, vector<Block>& servers)
{
	size_t	f = configFile.find('{', start);
	string	nameBlock = configFile.substr(start, f - start);
	int		o = 0;
	int		c = 0;

	values.clear();
	splitStr(nameBlock, values);
	if (values[0] != "server")
	{
		if (values.size() != 2)
			throw runtime_error("Must be " + values[0] + " one way point");
		this->wayPoint = values[1];
		if (values[0] == "host")
			checkSimilarity(servers, this->wayPoint);
		else
		{
			if (this->wayPoint[0] != '/')
				throw runtime_error("No / prefix");
			checkSimilarity(conf.locations, this->wayPoint);
		}
	}
	start = f + 1;
	while (f < configFile.size())
	{
		if (configFile[f] == '{')
			o++;
		else if (configFile[f] == '}')
			c++;
		if (o == c)
		{
			conf.fillDirective(start, f - 1, configFile, values[0], servers);
			start = f + 1;
			return ;
		}
		f++;
	}
}

Block::Block() {}