#include "blue_prints.hpp"

void	errorPageDirective(vector<string>& values, map<int, std::string>& errorPage, string& nameBlock)
{
	int nbr;

	if (values.size() !=  2)
		throw runtime_error("Wrong values number");
	if (!strIsDigit(values[0]))
		throw runtime_error("Must be digit");
	nbr = atoi(values[0].c_str());
	if (values[0].size() > 3 || nbr < 100 || nbr >= 600)
		throw runtime_error("must be between 100 and 599");
	if (nameBlock != "server")
		errorPage.clear();
	checkSimilarity(nbr, errorPage);
	if (values[1][0] != '/')
		throw runtime_error("No / prefix");
	errorPage[nbr] = removeExtraS(values[1]);
}

void	directiveReturn(vector<string>& values, int& status, string& URL)
{
	int	nbr;

	if (values.size() != 2)
		throw runtime_error("Wrong values number");
	if (!strIsDigit(values[0]))
		throw runtime_error("Must be digit");
	nbr = atoi(values[0].c_str());
	if (values[0].size() > 3 || nbr < 100 || nbr >= 600)
		throw runtime_error("must be between 100 and 599");
	status = nbr;
	if (values[1][0] != '/')
		throw runtime_error("No / prefix");
	URL = removeExtraS(values[1]);
	Config::shouldReturn = 1;
}

static void	checkLastCharacter(size_t& nbr, size_t& size, char& c)
{
	int		B = 1024;
	size_t	rPower;

	if (c == 'K')
		rPower = B;
	else if (c == 'M')
		rPower = powf(B, 2);
	else if (c == 'G')
		rPower = powf(B, 3);
	else
		throw runtime_error("Invalid character\n");
	size = rPower * nbr;
	if (size / rPower != nbr)
		throw runtime_error("Value out of range");
}

void	convertToBytes(string str, size_t& size)
{
	int					i = 0;
	std::stringstream	ss;
	size_t				nbr;

	if (!isdigit(str[i]))
		throw runtime_error("Invalid size of body\n");
	while (str[i])
	{
		if (!isdigit(str[i]) && str[i + 1] == '\0')
			break ;
		else if (!isdigit(str[i]) && str[i + 1])
			throw runtime_error("Invalid size of body\n");
		i++;
	}
	ss << str;
	ss >> nbr;
	if (ss.fail())
		throw runtime_error("Value out of range");
	if (!str[i])
	{
		size = nbr;
		return ;
	}
	checkLastCharacter(nbr, size, str[i]);
}

void	fillVector(vector<string>& arr, vector<string>& values, string &nameBlock)
{
	size_t i = 0;

	if (nameBlock != "server")
		arr.clear();
	checkSimilarity(values);
	while (i < values.size())
	{
		arr.push_back(values[i]);
		i++;
	}
}

void	checkPermission(vector<string>& values, bool& var)
{
	if (values.size() !=  1)
		throw runtime_error("Wrong values number");
	if (values[0] == "off")
		var = false;
	else if (values[0] == "on")
		var = true;
	else
		throw runtime_error("Invalid value : " + values[0]);
}

void	methodsDirective(vector<string> &values, char& methods)
{
	size_t	i = 0;
	char	m = 0;


	while (i < values.size())
	{
		if (values[i] == "GET")
			m |= GET;
		else if (values[i] == "POST")
			m |= POST;
		else if (values[i] == "DELETE")
			m |= DELETE;
		else
			throw runtime_error(string("Invalid Method: ") + values[i]);
		i++;
	}
	checkSimilarity(values);
	methods = m;
}
