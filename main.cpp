#include "multiplexing.hpp"

void checkConfigFile(WebServer &web, string av)
{
	std::ifstream	readFile(av.c_str());
	string			configFile;
	int				fd;
	string			ext = ".conf";
	int				start = av.length() - ext.length();

	if (start < 0 || av.substr(start, ext.length()) != ext)
		throw runtime_error("Invalid File Format");
	fd = open(av.c_str(), __O_DIRECTORY);
	if (fd != -1)
	{
		readFile.close();
		close(fd);
		throw runtime_error("[" + av + "] Is Directory");
	}
	else if (!readFile.is_open())
		throw runtime_error("[" + av + "] not found");
	getline(readFile, configFile, '\0');
	if (readFile.fail())
		throw runtime_error("can not read file");
	readFile.close();
	web.parseConfigFile(configFile);
}

int main(int ac, char *av[])
{
	EventManager	manager;
	
	try
	{
		if (ac != 2)
			throw runtime_error("Should be ./webserv [configuration file]");
		checkConfigFile(manager.getConfig(), av[1]);
		manager.setupServer();
		manager.startServer();
	}
	catch(const std::exception& e)
	{
		std::cerr << "\033[1;31mError ➜ \033[0m" << e.what() << "\n";
		return 1;
	}
	return 0;
}
