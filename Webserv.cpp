#include "blue_prints.hpp"

static void	checkBlockServer(int i, string configFile)
{
	int	o = 0;
	int	c = 0;

	while (isspace(configFile[i]))
		i++;
	if (configFile[i] != '{')
		throw runtime_error("Must be '{'");
	while (configFile[i])
	{
		if (configFile[i] == '{')
			o++;
		else if (configFile[i] == '}')
			c++;
		if (o == c)
			return ;
		i++;
	}
	if (o != c)
		throw runtime_error("Unexpected  '{}'");
}

static void	checkBlocks(string configFile, vector<Block>& servers)
{
	vector<string>	values;
	size_t			i = 0;
	int				n = 0;

	while (i < configFile.size())
	{
		while (isspace(configFile[i]))
			i++;
		if (i >= configFile.size())
			break;
		if (!n && configFile.substr(i, 6) == "server")
		{
			Block	serverBlock;

			checkBlockServer(i + 6, configFile);
			serverBlock.parseBlock(configFile, i, values, servers);
			if (!serverBlock.conf.IP.size())
			{
				serverBlock.conf.IP.push_back(0);
				serverBlock.conf.PORT.push_back(htons(8000));
			}
			servers.push_back(serverBlock);
			n = 1;
		}
		else
			throw runtime_error("Must contain only a server block");
		i++;
	}
	if (!n)
		throw runtime_error("Server block does not exist");
}

WebServer::WebServer() {}

void	WebServer::parseConfigFile(string& configFile)
{
	checkBlocks(configFile, servers);
}
