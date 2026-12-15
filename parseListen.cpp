#include "blue_prints.hpp"

static void	checkNumOfPoints(string str, char c)
{
	int point = 0;
	int i = 0;

	while (str[i])
	{
		if (str[i] == c)
			point++;
		i++;
	}
	if (c == '.' && point != 3)
		throw runtime_error("Invalid Syntax");
	else if (c == ':' && point != 1)
		throw runtime_error("Invalid Syntax");
}

static void checkNumValid(vector<string>& ip)
{
	size_t i = 0;

	while (i < ip.size())
	{
		if (ip[i].size() > 3 || atoi(ip[i].c_str()) > 255)
			throw runtime_error("must be less than 256");
		i++;
	}
}

void	partIP(string str, vector<int>& IP, vector<int>& PORT, int p)
{
	vector<string>	strIP;
	vector<string>	listen;
	size_t			i = 0;
	int				dot = 0;
	int				nbr;

	splitWithSep(str, listen, ":");
	if (p && listen.size() != 2)
		throw runtime_error("must be IP and/or PORT");
	i = 0;
	while (listen[0][i])
	{
		if (listen[0][i] == '.')
			dot++;
		if (listen[0][i] != '.' && !isdigit(listen[0][i]))
			throw runtime_error("Invalid IP: must be digit");
		i++;
	}
	splitWithSep(listen[0], strIP, ".");
	if (strIP.size() != 4)
		throw runtime_error("Invalid IP: must be 4 bytes");
	checkNumValid(strIP);
	memset(&nbr, atoi(strIP[0].c_str()), 4);
	memset(&nbr, atoi(strIP[1].c_str()), 3);
	memset(&nbr, atoi(strIP[2].c_str()), 2);
	memset(&nbr, atoi(strIP[3].c_str()), 1);
	IP.push_back(htonl(nbr));
	if (p)
	{
		if (!strIsDigit(listen[1]))
			throw runtime_error("Invalid PORT: must be digit");
		if (listen[1].size() > 5 || atoi(listen[1].c_str()) > 65535)
			throw runtime_error("must be less than 65536");
		PORT.push_back(htons(atoi(listen[1].c_str())));
	}
	else
		PORT.push_back(htons(80));
}

void	Config::parseListen(string str)
{
	if (str.find('.') != -1UL && str.find(':') != -1UL)
	{
		checkNumOfPoints(str, '.');
		checkNumOfPoints(str, ':');
		partIP(str, IP, PORT, 1);
	}
	else if (str.find('.') != -1UL)
	{
		checkNumOfPoints(str, '.');
		partIP(str, IP, PORT, 0);
	}
	else
	{
		if (!strIsDigit(str))
			throw runtime_error("Invalid PORT: must be digit");
		IP.push_back(0);
		PORT.push_back(htons(atoi(str.c_str())));
	}

	checkSimilarity(IP, PORT);
}
