#include "multiplexing.hpp"

size_t	getClientMaxBodySize(Block block, string path, json& obj)
{
	string		dest;
	size_t		i = 0;
	long		j = -1;
	long		size = 0;
	size_t		start = 0;
	size_t		newsize = 0;
	Block		oldBlock = block;

	while (i < oldBlock.conf.locations.size())
	{
		dest = path;
		start = oldBlock.conf.locations[i].wayPoint.size();
		size = dest.size() - start;
		if (size <= (long)dest.size() && size >= 0)
			dest.erase(start, size);
		if (oldBlock.conf.locations[i].wayPoint[start - 1] != '/')
			oldBlock.conf.locations[i].wayPoint += '/';
		if (dest[dest.size() - 1] != '/')
			dest += '/';
		if (dest == oldBlock.conf.locations[i].wayPoint)
		{
			size = oldBlock.conf.locations[i].wayPoint.size();
			if (newsize <= start)
			{
				newsize = size;
				block = oldBlock.conf.locations[i];
				j = i;
			}
		}
		i++;
	}
	obj["locationIndex"] = j;
	return (block.conf.max_body_size);
}

static int	HexToDec(size_t& num, string str)
{
	int		i;
	int		len = str.length();
	string	hex = "0123456789ABCDEF";
	
	if (len > 16)
		return 0;
	strToUpper(str);
	i = -1;
	while (str[++i])
	{
		if (!isdigit(str[i]) && (str[i] < 'A' || str[i] > 'F'))
			return 0;
	}
	i = 0;
	while (str[i])
	{
		int f = hex.find(str[i]);
		num += f * pow(16, len - i - 1);
		i++;
	}
	return 1;
}

int parseBody_TransferEnconding(json& obj, EventManager::Event& e)
{
	json&		body = obj.at("reqBody").toJson();
	string&		buff = obj.at("reqMssg").toString();
	string&		name = body.at("nameFile").toString();
	size_t&		size = body.at("size").toULong();
	long&		fd = body.at("fd").toLong();
	size_t&		clientMaxBodySize = obj.at("clientMaxBodySize").toULong();
	size_t		hexEnd = buff.find("\r\n");
	size_t		dataEnd;
	size_t		start = 0;
	

	if (fd == -1)
	{
		fd = e.create(name.c_str(), O_CREAT|O_TRUNC|O_WRONLY, 0644);
		if (fd == -1)
			return (obj["status"] = 500, 1);
	}
	if (hexEnd != string::npos)
		dataEnd = buff.find("\r\n", hexEnd + 2);
	while (hexEnd != string::npos && dataEnd != string::npos)
	{
		size_t		hexNbr = 0;
		string	data;
		if (!HexToDec(hexNbr, buff.substr(start,  hexEnd - start)))
			return (e.close(fd), obj["status"] = 400, 1);
		size += hexNbr;
		if (clientMaxBodySize < size)
			return (obj["status"] = 413, 1);
		start = hexEnd + 2;
		data = buff.substr(start, dataEnd - start);
		if (data.length() < hexNbr || (!hexNbr && data.length()))
			return (e.close(fd), obj["status"] = 400, 1);
		if (data.empty()) //@ Complete Body
		{
			e.close(fd);
			body["max_size"] = size;
			buff.clear();
			body.erase("fd");
			return 1;
		}
		if (write(fd, data.c_str(), hexNbr) == -1)
		{
			e.close(fd);
			buff.clear();
			body.erase("fd");
			obj["status"] = 500;
			return 1;
		}
		start = dataEnd + 2;
		hexEnd = buff.find("\r\n", start);
		if (hexEnd != string::npos)
			dataEnd = buff.find("\r\n", hexEnd + 2);
	}
	buff.erase(0, start);
	return 0;
}

int	parseBody_ContentLength(json& obj, EventManager::Event& e)
{
	json&	body = obj.at("reqBody").toJson();
	string&	buff = obj.at("reqMssg").toString();
	long&	fd = body.at("fd").toLong();
	string&	name = body.at("nameFile").toString();
	size_t&	cLength = body.at("max_size").toULong();
	size_t&	size = body.at("size").toULong();

	if (fd == -1)
	{
		fd = e.create(name, O_CREAT|O_TRUNC|O_WRONLY, 0644);
		if (fd == -1)
			return (obj["status"] = 500, 1);
	}
	if (buff.length() + size >= (size_t)cLength) //@ Complete Body
	{
		if (write(fd, buff.c_str(), cLength - size) == -1)
			obj["status"] = 500;
		e.close(fd);
		body.erase("fd");
		buff.clear();
		return 1;
	}
	if (write(fd, buff.c_str(), buff.length()) == -1)
	{
		e.close(fd);
		body.erase("fd");
		buff.clear();
		obj["status"] = 500;
		return 1;
	}
	size += buff.length();
	buff.clear();
	return 0;
}

size_t	getServerIndex(json& headers, WebServer& web)
{
	size_t	i;
	string	host;

	if (headers.find("host") == headers.end())
		return (web.servers.size() - 1);
	host = headers.at("host").toString();
	i = 0;
	while (i < web.servers.size())
	{
		if (host == web.servers[i].wayPoint)
			return i;
		i++;
	}
	return (web.servers.size() - 1);
}

int	getKeyValue(json& headers, json& obj, size_t& end, string& line)
{
	string	key;
	string	value;
	string	httpV = obj.at("httpVersion").toString();
	size_t	dPoint = line.find(':');
	long&	num_headers = headers["num_headers"].toLong();

	if (dPoint == string::npos)
		return 0;
	key = line.substr(0, dPoint);
	if (strIsSpace(key))
		return (obj["status"] = 400, 0);
	value = line.substr(dPoint + 1, end - dPoint + 1);
	skipWhiteSpaces(value);
	//^	check limits of header
	if (num_headers > MAXHEADERS)
		return (obj["status"] = 400, 0);
	//if (key.length() + value.length() > MAXLINE || num_headers > MAXHEADERS
	//	|| value.find('\r') != string::npos || value.find('\n') != string::npos || value.find('\0') != string::npos)
	//	return (obj["status"] = 400, 0);
	strtoLower(key);
	if ((key == "host" || key == "transfer-encoding") && httpV == "HTTP/1.0")
		return (obj["status"] = 400, 0);
	if (headers.find(key) != headers.end())
	{
		if (key == "content-length" || key == "host" || key == "transfer-encoding")
			return (obj["status"] = 400, 0);
		headers.at(key).toString() += ", " + value;
	}
	else
		headers[key] = value;
	num_headers++;
	return 1;
}

int	parseHeaders(json& obj, EventManager::Event& e)
{
	json&		headers = obj.at("headers").toJson();
	string&		buff = obj.at("reqMssg").toString();
	size_t		start = 0;
	size_t		end = buff.find("\r\n");
	string		line;
	WebServer&	web = e.getConfig();

	while (end != string::npos)
	{
		line = buff.substr(start, end - start);
		if (line.length() > MAXLINE || !strIsPrint(line))
			return (obj["status"] = 400, 1);
		if (line.empty()) //@ Complete Headers
		{
			headers.erase("num_headers");
			buff.erase(0, start + 2);
			//^	If Connection exist
			if (headers.find("connection") != headers.end() && headers.at("connection").toString() == "keep-alive")
				obj["connected"] = true;
			//# Get index of servers when found Host
			obj["serverIndex"] = getServerIndex(headers, web);
			//# Get Client Max Body Size
			obj["clientMaxBodySize"] = getClientMaxBodySize(web.servers[obj.at("serverIndex").toULong()], obj.at("path").toString(), obj);
			if (obj.at("method").toString() == "GET" || obj.at("method").toString() == "DELETE")
				return 1;
			//^	If Content-Length and Transfer-Encoding not found in headers
			if (headers.find("content-length") == headers.end() && (headers.find("transfer-encoding") == headers.end()
				|| (headers.find("transfer-encoding") != headers.end() && headers.at("transfer-encoding").toString() != "chunked")))
				return (obj["status"] = 400, 1);
			obj["reqBody"] = json();
			obj.at("reqBody").toJson()["size"] = 0UL;
			obj.at("reqBody").toJson()["nameFile"] = TMP + generateRandom(10) + obj.at("ipClient").toString() + ".body";
			obj.at("reqBody").toJson()["fd"] = -1;
			//^	Parse body with Transfer-Encoding
			if (headers.find("transfer-encoding") != headers.end() && headers.at("transfer-encoding").toString() == "chunked")
			{
				obj["parse"] = 3;
				return parseBody_TransferEnconding(obj, e);
			}
			//^	Parse body with Content-Length
			if (!strIsDigit(headers.at("content-length").toString()))
				return (obj["status"] = 400, 1);
			obj.at("reqBody").toJson()["max_size"] = std::strtoul(headers.at("content-length").toString().c_str(), NULL, 10);
			//#	Check if Content-Length greater than client_max_body_size
			if (obj.at("clientMaxBodySize").toULong() < obj.at("reqBody").toJson()["max_size"].toULong())
				return (obj["status"] = 413, 1);
			obj["parse"] = 2;
			return parseBody_ContentLength(obj, e);
		}
		if (!getKeyValue(headers, obj, end, line))
		{
			if (obj.at("status").toLong() == 400)
				return 1;
			start = end + 2;
			end = buff.find("\r\n", start);
			continue ;
		}
		start = end + 2;
		end = buff.find("\r\n", start);
	}
	buff.erase(0, start);
	return 0;
}

int	percentEncoding(string& path)
{
	size_t	f = path.find('%');
	size_t	a = path.find('+');
	int		pos = 0;

	while (a != string::npos)
	{
		path.replace(a, 1, 1, ' ');
		a = path.find('+');
	}
	while (f != string::npos)
	{
		size_t	nbr = 0;
		string	str = path.substr(f + 1, 2);

		if (str.length() == 2 && HexToDec(nbr, str) && f + 1 < path.length())
			path.replace(f, 3, 1, nbr);
		if (!nbr)
			return 0;
		pos = f + 1;
		f = path.find('%', pos);
	}
	return 1;
}

int	parseRequestLine(json &obj, EventManager::Event& e)
{
	vector<string>	words;
	string			reqLine;
	string& 		buff = obj.at("reqMssg").toString();
	size_t			f = buff.find("\r\n");

	if (f == string::npos)
		return 0;
	reqLine = buff.substr(0, f);
	if (reqLine.size() > MAXLINE || std::count(reqLine.begin(), reqLine.end(), ' ') != 2)
		return (obj["status"] = 400, 1);
	splitStr(reqLine, words);
	if (words.size() != 3 || !isupper(reqLine[0]) || !isdigit(reqLine[reqLine.length() - 1]) || !strIsPrint(reqLine))
		return (obj["status"] = 400, 1);
	size_t i = 0;
	while (i < reqLine.length())
	{
		if (reqLine[i] == ' ' && (isspace(reqLine[i - 1]) || isspace(reqLine[i + 1])))
			return (obj["status"] = 400, 1);
		i++;
	}
	if (words[0] != "DELETE" && words[0] != "POST" && words[0] != "GET")
		return (obj["status"] = 405, 1);
	if (words[2] != "HTTP/1.1" && words[2] != "HTTP/1.0")
		return (obj["status"] = 400, 1);
	obj["method"] = words[0];
	if (!percentEncoding(words[1]))
		return (obj["status"] = 400, 1);
	if (words[1][0] != '/')
		return (obj["status"] = 400, 1);
	obj["path"] = removeExtraS(words[1]);
	obj["httpVersion"] = words[2];
	obj["headers"] = json();
	obj.at("headers").toJson()["num_headers"] = 1L;
	obj["parse"] = 1;
	buff.erase(0, f + 2);
	return parseHeaders(obj, e);
}

void	EventManager::Event::readRequest(json &obj){
	ssize_t	numBytes;
	int		pevent = getRevent();
	char	buff[MAXBUFF];
	int		(*arrFunc[])(json&, Event&) = {&parseRequestLine, &parseHeaders, &parseBody_ContentLength, &parseBody_TransferEnconding};

	if (pevent & (POLLERR | POLLHUP))
		return (mark(), remove());
	if (!(pevent & POLLIN))
		return (postpone());
	if(obj.empty())
	{
		reset();
		obj["ipClient"] = getData().at("ip").toString();
		obj["reqMssg"] = "";
		obj["connected"] = false;
		obj["method"] = "";
		obj["status"] = 200;
		obj["parse"] = 0;
	}
	numBytes = recv(getFd(), buff, MAXBUFF, MSG_DONTWAIT);
	if (numBytes <= 0)
		return (remove());
	obj.at("reqMssg").toString().append(buff, numBytes);
	if (!arrFunc[obj.at("parse").toLong()](obj, *this))
		return requeue();
	obj.erase("parse");
	obj.erase("reqMssg");
	obj.erase("clientMaxBodySize");
	setPollEvent(POLLOUT);
	nextEvent(SENDRESPONSE, obj);
}
