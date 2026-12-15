#include "Evariable.hpp"

char	*strcopy(std::string str)
{
	size_t	i = 0;

	char	*dest = new	char[str.size() + 1];
	while (str[i])
	{
		dest[i] = str[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

void	Evariable::setenv(void)
{
	std::map<std::string, std::string>::iterator	it = mymap.begin();
	std::string										str;
	size_t											i = 0;
	while (it != mymap.end())
	{
		str = it->first + "=" + it->second;
		env[i] = strcopy(str);
		i++;
		it++;
	}
	env[i] = NULL;
}

std::string toUpper(const std::string &s)
{
    size_t      i = 0;
    std::string result = s;

    while (i < result.size())
    {
        result[i] =  std::toupper(result[i]);
		if (result[i] == '-')
			result[i] = '_';
        i++;
    }
	if (s == "content-length" || s == "content-type")
		return (result);
    return("HTTP_" + result);
}

Evariable::Evariable(Response &response)
{
	size_t				i = 0;
	std::stringstream	ss;
	std::string			key;

    mymap["GATEWAY_INTERFACE"] = "CGI/1.1";
	mymap["QUERY_STRING"] = response.Query_string;
	if (response.Path_info.empty())
		mymap["PATH_INFO"] = "/";
	else
		mymap["PATH_INFO"] = response.Path_info;
	mymap["SERVER_NAME"] = "serverName";
	mymap["SERVER_SOFTWARE"] = "MyServer/0.1";
	mymap["REDIRECT_STATUS"] = "200";
	mymap["REQUEST_METHOD"] = response.request.at("method").toString();
	mymap["SERVER_PROTOCOL"] = "HTTP/1.0";
	mymap["SCRIPT_FILENAME"] = response.cgiFile;
	if (response.request.at("method").toString() == "POST")
	{
		ss << response.request.at("reqBody").toJson().at("max_size").toULong();
		mymap["CONTENT_LENGTH"] = ss.str();
	}
	while (i < response.request.at("headers").toJson().getKeys().size())
	{
		key = toUpper(response.request.at("headers").toJson().getKeys()[i]);
		if (key != "HTTP_TRANSFER_ENCODING")
			mymap[key] = response.request.at("headers").toJson().at(response.request.at("headers").toJson().getKeys()[i]).toString();
		i++;
	}
	env = new char*[mymap.size() + 1];
	i = 0;
	setenv();
	response.env = env;
}

Evariable::~Evariable(void)
{
}

char	**Evariable::getenv(void)
{
	return (env);
}
