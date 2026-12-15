#include "blue_prints.hpp"

bool	strIsPrint(string& str)
{
	size_t	i = 0;
	while (i < str.length())
	{
		if (!isprint(str[i]))
			return false;
		i++;
	}
	return true;
}

void	strToUpper(string& str)
{
	size_t i = 0;

	while (i < str.length())
	{
		str[i] = toupper(str[i]);
		i++;
	}
}

void	strtoLower(string& str)
{
	size_t i = 0;

	while (i < str.length())
	{
		str[i] = towlower(str[i]);
		i++;
	}
}

bool	strIsSpace(string& str)
{
	size_t i = 0;
	
	while (str[i])
	{
		if (isspace(str[i]))
			return true;
		i++;
	}
	return false;
}


bool	strIsDigit(string& str)
{
	size_t i = 0;
	
	while (str[i])
	{
		if (!isdigit(str[i]))
			return false;
		i++;
	}
	return true;
}


void	skipWhiteSpaces(string& str)
{
	size_t i = 0;
	size_t j = str.size() - 1;

	
	while (isspace(str[i]))
		i++;
	while (isspace(str[j]))
		j--;
	str = str.substr(i, j - i + 1);
}

void	splitStr(string str, vector<string>& values)
{
	std::stringstream	s(str);
	string				word;

	while (s >> word)
		values.push_back(word);
	s.str("");
}

void	splitWithSep(string str, vector<string>& values, string seperator)
{
	int		end = str.find(seperator);
	string	s;

	while (end != -1)
	{
		s = str.substr(0, end);
		if (!s.empty())
			values.push_back(s);
		str.erase(str.begin(), str.begin() + end + 1);
		end = str.find(seperator);
	}
	s = str.substr(0, end);
	if (!s.empty())
		values.push_back(s);
}