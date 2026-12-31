#include "Response.hpp"

static int	checkCgiHeaders(std::string &str)
{
	size_t	i = 0;
	while (str[i] && i == ' ')
		i++;
	size_t	pos = str.find(":", i);
	if (pos == std::string::npos || pos == 0)
		return (0);
	return (1);
}

static void	findLocation(Response &response)
{
	long	size = 0;
	long	index = response.request.at("locationIndex").toLong();

	if (index < 0)
		return ;
	response.blue_print = response.blue_print.conf.locations[index];
	size = response.blue_print.wayPoint.size();
	if (response.request.find("Object") != response.request.end())
		return ;
	if (response.blue_print.wayPoint == "/")
		response.path.insert(0, "/");
	response.OldPath = response.path.substr(0, size);
	response.path.erase(0, size);
}

static void	toUper(std::string &src)
{
	size_t	i = 0;

	while (src[i] && src[i] != ':')
	{
		src[i] = std::toupper(src[i]);
		if (src[i] == '-')
			src[i] = '_';
		i++;
	}
}

static int	tackeCgivalue(std::string src, Response &response, int &checkBodySize)
{
	toUper(src);
    size_t			pos = src.find("STATUS:");
    size_t          i = 0;
	char			*end;
    
    if (pos != std::string::npos)
    {
        std::string str = src.substr(pos + 7);
        response.status_code = atoi(str.c_str());
        while (i < str.size() && (str[i] == ' ' || str[i] == '\t'))
            i++;
        while (isdigit(str[i]))
            i++;
        while (i < str.size() && (str[i] == ' ' || str[i] == '\t'))
            i++;
        response.statusText = str.substr(i, str.size() - i);
		return (1);
    }
    pos = src.find("CONTENT_TYPE:");
    if (pos != std::string::npos && !i)
	{
        response.contentType = src.substr(pos + 13);
		while (i < response.contentType.size() && (response.contentType[i] == ' ' || response.contentType[i] == '\t'))
            i++;
		response.contentType.erase(0, i);
		return (1);
	}
    pos = src.find("CONTENT_LENGTH:");
    if (pos != std::string::npos && !i)
	{
		response.bodySize = strtol(src.substr(pos + 15).c_str(), &end, 10);
		checkBodySize = response.bodySize;
		return (1);
	}
	return (0);
}

static int	checkStatusCode(int statusCode)
{
	std::vector<int>	validStatus;

	validStatus.push_back(200);
	validStatus.push_back(201);
	validStatus.push_back(204);
	validStatus.push_back(301);
	validStatus.push_back(302);
	validStatus.push_back(0);
	if (std::find(validStatus.begin(), validStatus.end(), statusCode) != validStatus.end())
		return (0);
	return (1);
}

static std::string DecToHex(unsigned char c)
{
    const char *hex = "0123456789ABCDEF";
    std::string res;

    res += '%';
    res += hex[c / 16];
    res += hex[c % 16];
    return (res);
}

static std::string	generateHref(std::string fileName)
{
	size_t				i = 0;
	std::string			str;
	std::string			result;
	std::vector<char>	vector(3);

	vector[0] = '.';
	vector[1] = '-';
	vector[2] = '_';
	while (i < fileName.size())
	{
		if (!std::isalpha(fileName[i]) && !std::isdigit(fileName[i])
			&& std::find(vector.begin(), vector.end(), fileName[i]) == vector.end())
		{
			result += DecToHex(fileName[i]);
		}
		else
			result += fileName[i];
		i++;
	}
	return (result);
}

static std::string	getStatusText(Response &response)
{
	std::map<int, std::string>				myMap;
	std::map<int, std::string>::iterator	it;

	myMap[200] = "OK";
	myMap[201] = "Created";
	myMap[204] = "No Content";
	myMap[301] = "Moved Permanently";
	myMap[302] = "Moved Temporarily";
	myMap[400] = "Bad Request";
	myMap[403] = "Forbidden";
	myMap[404] = "Not Found";
	myMap[413] = "Content Too Large";
	myMap[405] = "Method Not Allowed";
	myMap[500] = "Internal Server Error";
	myMap[501] = "Not Implemented";
	myMap[502] = "Bad Gateway";
	it = myMap.find(response.status_code);
	if (it != myMap.end() && it->second == response.statusText)
		return (response.statusText);
	else if (response.statusText[0])
		response.status_code = 200;
	return (myMap[response.status_code]);
}

static std::string determinExtension(std::string contentType)
{
	std::map<std::string, std::string> mimeTypes;

	mimeTypes["text/html"] = ".html";
	mimeTypes["text/html"] = ".htm";
	mimeTypes["text/css"] = ".css";
	mimeTypes["text/plain"] = ".txt";
	mimeTypes["text/csv"] = ".csv";
	mimeTypes["application/xml"] = ".xml";
	mimeTypes["application/javascript"] = ".js";
	mimeTypes["image/png"] = ".png";
	mimeTypes["image/jpeg"] = ".jpg";
	mimeTypes["image/jpeg"] = ".jpeg";
	mimeTypes["image/gif"] = ".gif";
	mimeTypes["image/bmp"] = ".bmp";
	mimeTypes["image/svg+xml"] = ".svg";
	mimeTypes["image/x-icon"] = ".ico";
	mimeTypes["video/mp4"] = ".mp4";
	mimeTypes["image/webp"] = ".webp";
	mimeTypes["application/pdf"] = ".pdf";
	mimeTypes["application/msword"] = ".doc";
	mimeTypes["application/vnd.openxmlformats-officedocument.wordprocessingml.document"] = ".docx";
	mimeTypes["application/vnd.ms-excel"] = ".xls"  ;
	mimeTypes["application/vnd.openxmlformats-officedocument.spreadsheetml.sheet"] = ".xlsx";
	mimeTypes["application/vnd.ms-powerpoint"] = ".ppt"  ;
	mimeTypes["application/vnd.openxmlformats-officedocument.presentationml.presentation"] = ".pptx";
	if (mimeTypes.find(contentType) != mimeTypes.end())
		return (mimeTypes[contentType]);
	return (".txt");
}

void	Response::updateStatusCode(int statusCode)
{
	std::stringstream	ss;

	ss << statusCode;
	this->status_code = statusCode;
	throw std::runtime_error(ss.str());
}


void	Response::setOFiles(json &Data)
{
	std::map<std::string, int>::iterator	it = arryFilesO.begin();

	while (it != arryFilesO.end())
	{
		arryFilesOJ[it->first] = it->second;
		it++;
	}
	Data["arryFilesOJ"] = arryFilesOJ;  
}

json	Response::toJson(void)
{
	json	Data;

	Data["status_code"] = status_code;
	Data["type"] = type;
	Data["pid"] = pid;
	Data["bytesSent"] = bytesSent;
	Data["buffer"] = buffer;
	Data["path"] = path;
	Data["Query_string"] = Query_string;
	Data["Path_info"] = Path_info;
	Data["extension"] = extension;
	Data["cgiFile"] = cgiFile;
	Data["contentType"] = contentType;
	Data["bodySize"] = bodySize;
	Data["normalSize"] = normalSize;
	Data["icanRead"] = icanRead;
	Data["statusText"] = statusText;
	Data["Cookie"] = Cookie;
	Data["timeOut"] = timeOut;
	Data["location"] = location;
	Data["filesToCloseJ"] = filesToCloseJ;
	Data["haveHeaderFormat"] = haveHeaderFormat;
	Data["removeHeaders"] = removeHeaders;
	Data["icanReadListing"] = icanReadListing;
	Data["BufferListingDName"] = BufferListingDName;
	Data["sendStatus"] = sendStatus;
	Data["emptyLine"] = emptyLine;
	setOFiles(Data);
	return (Data);
}

void	Response::getOFiles(json &Data)
{
	json						arry = Data.at("arryFilesOJ").toJson();
	std::vector<std::string>	fNames= arry.getKeys();
	size_t						i = 0;

	while (i < fNames.size())
	{
		arryFilesO[fNames[i]] = arry.at(fNames[i]).toLong();
		i++;
	}
}

void	Response::toValue(json &Data)
{
	status_code = Data.at("status_code").toLong();
	type = Data.at("type").toLong();
	pid = Data.at("pid").toLong();
	bytesSent = Data.at("bytesSent").toULong();
	buffer = Data.at("buffer").toString();
	path = Data.at("path").toString();
	Query_string = Data.at("Query_string").toString();
	Path_info = Data.at("Path_info").toString();
	extension = Data.at("extension").toString();
	cgiFile = Data.at("cgiFile").toString();
	contentType = Data.at("contentType").toString();
	bodySize = Data.at("bodySize").toULong();
	normalSize = Data.at("normalSize").toULong();
	timeOut = Data.at("timeOut").toBool();
	icanRead = Data.at("icanRead").toBool();
	statusText = Data.at("statusText").toString();
	Cookie = Data.at("Cookie").toString();
	location = Data.at("location").toString();
	filesToCloseJ = Data.at("filesToCloseJ").toJson();
	haveHeaderFormat = Data.at("haveHeaderFormat").toBool();
	removeHeaders = Data.at("removeHeaders").toBool();
	icanReadListing = Data.at("icanReadListing").toBool();
	BufferListingDName = Data.at("BufferListingDName").toString();
	sendStatus = Data.at("sendStatus").toBool();
	emptyLine = Data.at("emptyLine").toString();
	getOFiles(Data);
}

void	Response::closeFile(std::string name)
{
	std::vector<std::string>			filesToClose = filesToCloseJ.getKeys();
	std::vector<std::string>::iterator	it =
	std::find(filesToClose.begin(), filesToClose.end(), name);

	if (this->arryFilesO[name] >= 0)
		event.close(this->arryFilesO[name]);
	this->arryFilesO[name] = -1;
	if (it != filesToClose.end())
		filesToClose.erase(it);
}

void	Response::trackedFiles(void)
{
	std::vector<std::string>				filesToClose = filesToCloseJ.getKeys();
	size_t									i = 0;
	std::map<std::string, int>::iterator	it;

	while (i < filesToClose.size())
	{
		it = this->arryFilesO.find(filesToClose[i]);
		if (it != this->arryFilesO.end())
		{
			if (it->second >= 0)
				event.close(it->second);
			it->second = -1;
		}
		i++;
	}
	filesToCloseJ.clear();
}

void	Response::free(void)
{
	size_t	i = 0;

	while (this->env && this->env[i])
	{
		delete[] this->env[i];
		i++;
	}
	if (this->env)
		delete[] this->env;
	this->env = NULL;
}

std::string	Response::checkNewurl(std::string url, std::string newPath)
{
	size_t	size = url.rfind('/');
	
	if (size == url.size() - 1)
	{
		if (url != "/")
		{
			url.erase(size, 1);
			size = url.rfind('/');
		}
	}
	if (newPath == "..")
	{
		if (size == 0 || size == std::string::npos)
		{
			if (OldPath[0])
				return (OldPath);
            return "/";
		}
		return (url.erase(size, url.size() - size));
	}
	else if (newPath == ".")
		return (url);
	if(url[url.size() - 1] != '/')
		url += '/';
	return (url + newPath);
}

int	Response::checkForIndexFiles(void)
{
	std::string	path = this->path;
	size_t		i = 0;
	struct stat	s;

	while (i < this->blue_print.conf.index.size())
	{
		path += this->blue_print.conf.index[i];
		if (!stat(path.c_str(), &s) && !S_ISDIR(s.st_mode))
		{
			this->path = path;
			this->bodySize = s.st_size;
			findExtensions(this->path);
			if (access(path.c_str(), R_OK))
				updateStatusCode(403);
			return (1);
		}
		path = this->path;
		i++;
	}
	if (i && !this->blue_print.conf.showDir)
		updateStatusCode(404);
	return (0);
}

void	Response::generateFirstPartFromListingD(void)
{
	this->extension = ".html";
	this->buffer.append(
		"<!DOCTYPE html>\n"
		"<html lang=\"en\">\n"
		"<head>\n"
		"    <meta charset=\"UTF-8\">\n"
		"    <title>Index of ");
	this->buffer.append(this->path);
	this->buffer.append(
		"</title>\n"
		"    <style>\n"
		"        body {\n"
		"            font-family: monospace;\n"
		"            background: #000;\n"
		"            color: #fff;\n"
		"            font-size: 18px;\n"
		"        }\n"
		"        h1 {\n"
		"            font-size: 25px;\n"
		"            margin-bottom: 30px;\n"
		"        }\n"
		"        table {\n"
		"            width: 100%;\n"
		"            border-collapse: collapse;\n"
		"        }\n"
		"        th, td {\n"
		"            padding: 4px 8px;\n"
		"            text-align: left;\n"
		"        }\n"
		"        th {\n"
		"            border-bottom: 1px solid #aaa;\n"
		"        }\n"
		"        a {\n"
		"            text-decoration: none;\n"
		"        }\n"
		"        a:hover {\n"
		"            text-decoration: underline;\n"
		"        }\n"
		"    </style>\n"
		"</head>\n"
		"<body>\n"
		"    <h1>" );
		this->buffer.append(this->path);
		this->buffer.append(
		"</h1>\n"
		"    <table>\n"
		"        <tr>\n"
		"            <th>Name</th>\n"
		"        </tr>\n");
}

void	Response::generateSecondPartFromListingD(void)
{
	size_t			i = 0;
	struct dirent	*smydir;

	smydir = readdir(this->myDirectory);
	while (smydir)
	{
		this->buffer.append(
			"        <tr style=\"border-bottom:1px solid #ddd;\">\n"
			"            <td style=\"padding:6px 10px;\">\n"
			"                  <a href=\"");
		this->buffer.append(
			checkNewurl(this->request.at("path").toString(), generateHref(smydir->d_name)));
		this->buffer.append(
			"\" style=\"text-decoration:none;color:#0066cc;\">");
		this->buffer.append(string("{") + smydir->d_name + "}");
		this->buffer.append(
			"</a>\n"
			"            </td>\n"
			"        </tr>\n");
		i++;
		if (i == NUMBER_LISTING)
			break ;
		smydir = readdir(this->myDirectory);
	}
	if (!smydir)
	{
		this->buffer.append(
			"    </table>\n"
			"</body>\n"
			"</html>\n");
		if (write(this->arryFilesO["StaticFileFD"], this->buffer.c_str(), this->buffer.size()) < 0)
		{
			trackedFiles();
			updateStatusCode(500);
		}
		this->buffer.clear();
		this->icanReadListing = true;
		return ;
	}
	if (write(this->arryFilesO["StaticFileFD"], this->buffer.c_str(), this->buffer.size()) < 0)
	{
		trackedFiles();
		updateStatusCode(500);
	}
	this->buffer.clear();
}

void	Response::listDir(void)
{
	if (!this->myDirectory && !icanReadListing)
	{
		if (checkForIndexFiles())
		{
			this->type = ISFILE;
			this->blue_print.conf.cgi.clear();
			getContentFile();
			return ;
		}
		if (!this->blue_print.conf.showDir)
			updateStatusCode(403);
		this->myDirectory = event.opendir(this->path);
		if (!this->myDirectory)
			updateStatusCode(500);
		this->BufferListingDName = TMP + generateRandom(10) + this->request.at("ipClient").toString() + ".buff";
		this->arryFilesO["StaticFileFD"] = event.create(this->BufferListingDName.c_str(), O_RDWR | O_CREAT | O_TRUNC, 0644);
		if (this->arryFilesO["StaticFileFD"] < 0)
		{
			event.closedir();
			updateStatusCode(500);
		}
		this->filesToCloseJ["StaticFileFD"];
		generateFirstPartFromListingD();
	}
	if (!icanReadListing)
	{
		generateSecondPartFromListingD();
		buffer.clear();
		request["Object"] = toJson();
		event.requeue();
	}
	else
	{
		if (this->myDirectory)
		{
			event.closedir();
			trackedFiles();
			struct stat	s;
			if (stat(this->BufferListingDName.c_str(), &s))
			{
				trackedFiles();
				updateStatusCode(500);
			}
			this->bodySize = s.st_size;
		}
		readStaticFile(this->BufferListingDName);
	}
}

int	Response::findeErrorPage(void)
{
	struct stat								s;
	std::map<int, std::string>::iterator	it = this->blue_print.conf.errorPage.find(this->status_code);
	
	this->path = this->blue_print.conf.root;
	if (it != this->blue_print.conf.errorPage.end())
	{
		this->path += it->second;
		if (!stat(this->path.c_str(), &s) && !S_ISDIR(s.st_mode))
		{
			this->bodySize = s.st_size;
			findExtensions(this->path);
			readStaticFile(this->path);
			return (1);
		}
		return (0);
	}
	return (0);
}

std::string Response::generateHttpErrorPage(std::string statusCode)
{
    std::string			html;

	buffer.clear();
	if (findeErrorPage())
		return ("");
	this->extension = ".html";
    html += "<!DOCTYPE html>\r\n";
    html += "<html lang=\"en\">\r\n";
    html += "<head>\r\n";
    html += "    <meta charset=\"UTF-8\">\r\n";
    html += "    <title>" + statusCode + " " + getStatusText(*this) + "</title>\r\n";
    html += "    <style>\r\n";
    html += "        body { font-family: Arial, sans-serif; background: #f2f2f2; color: #333; text-align: center; padding: 50px; }\r\n";
    html += "        h1 { font-size: 50px; }\r\n";
    html += "        p { font-size: 20px; }\r\n";
    html += "        .code { font-weight: bold; font-size: 30px; }\r\n";
    html += "    </style>\r\n";
    html += "</head>\r\n";
    html += "<body>\r\n";
    html += "    <h1>" + statusCode + " " + getStatusText(*this) + "</h1>\r\n";
    html += "    <p>The server returned an error while trying to process your request.</p>\r\n";
    html += "    <p class=\"code\">Error " + statusCode + ": " + getStatusText(*this) + "</p>\r\n";
    html += "</body>\r\n";
    html += "</html>\r\n";
	this->request["connected"] = false;
    return (html);
}

void	Response::setResponseMembers(void)
{
	this->status_code = 0;
	this->type = 0;
	this->pid = 0;
	this->sendStatus = true;
	this->bodySize = 0;
	this->normalSize = 0;
	this->bytesSent = 0;
	this->timeOut = false;
	this->icanRead = false;
	this->emptyLine = "\r\n";
	this->haveHeaderFormat = true;
	this->myDirectory = event.getdir();
	this->removeHeaders = false;
	this->arryFilesO["StaticFileFD"] = -1;
	this->arryFilesO["requestBodyFD"] = -1;
	this->arryFilesO["cgiOutputFD"] = -1;
	this->arryFilesO["StaticFileFDP"] = -1;
	this->arryFilesO["first_arryFdIN"] = -1;
	this->arryFilesO["first_arryFdOU"] = -1;
	this->arryFilesO["second_arryFdIN"] = -1;
	this->arryFilesO["second_arryFdOU"] = -1;
	this->env = NULL;
	this->arv = NULL;
	this->icanReadListing = false;
	if (this->request.find("Object") != this->request.end())
		toValue(this->request.at("Object").toJson());
}

void	Response::findExtensions(std::string str)
{
	size_t	index = str.rfind('.');

	this->cgiFile = str;
	if (str[0])
		this->path = str;
	if (index == std::string::npos)
	{
		this->extension = "";
		return ;
	}
	this->extension = str.substr(index, str.size() - index);
}

void	Response::markAsInvalid(void)
{
	buffer.clear();
	removeHeaders = false;
	icanRead = false;
	emptyLine = "\r\n";
	contentType.clear();
	statusText.clear();
	bodySize = 0;
	updateStatusCode(status_code);
}

void	Response::removeCgiHeaders(void)
{
	std::string str;
	long		end = 0;
	long		oend = 0;
	int			check = 0;
	int			checkBodySize = 0;

	end = buffer.find("\r\n\r\n");
	if (end != (long)std::string::npos)
		end = buffer.find("\r\n");
	str = buffer.substr(0, end);
	if (end != (long)std::string::npos)
	{
		while (1)
		{
			size_t i = 0;
			while (i < str.size() && str[i] != '\r')
			{
				if (str[i] == '\0' || str[i] == '\n')
				{
					check = 2;
					break ;
				}
				i++;
			}
			if (check == 2)
				break ;
			check = checkCgiHeaders(str);
			if (!check)
				break ;
			check = tackeCgivalue(str, *this, checkBodySize);
			if (check)
			{
				buffer.erase(oend, end - oend + 2);
				end = oend - 2;
			}
			else
				oend = end + 2;
			if (!checkBodySize)
				bodySize -= str.size() + 2;
			end = buffer.find("\r\n", end + 2);
			if (end == (long)std::string::npos && !contentType[0])
				break ;
			else if (end == (long)std::string::npos)
			{
				removeHeaders = 0;
				return ;
			}
			str = buffer.substr(oend, end - oend);
			if (end == oend)
			{
				if (!checkBodySize)
					bodySize -= 2;
				if (!contentType[0])
					break ;
				removeHeaders = 0;
				return ;
			}
		}
	}
	status_code = 502;
	markAsInvalid();
}

int	Response::SendBuffer(void)
{
	long			newSize;
	std::string 	str;

	if (removeHeaders)
		removeCgiHeaders();
	if (!bytesSent)
	{
		str = generateHttpHeaders();
		buffer.insert(0, str);
	}
	newSize = this->buffer.size();
	ssize_t n = send(this->event.getFd(), this->buffer.c_str(), newSize, MSG_DONTWAIT | MSG_NOSIGNAL);
	if (n <= 0 && !bytesSent)
		buffer.erase(0, str.size());
	if (n >= 0)
	{
		bytesSent += n;
		if (n < newSize)
		{
			buffer.erase(0, n);
			request["Object"] = toJson();
			event.requeue();
		}
		else
			buffer.clear();
	}
	else
	{
		trackedFiles();
		status_code = 500;
		sendStatus = false;
		return (0);
	}
	return (1);
}

void	Response::readStaticFile(std::string FileName)
{
	char	buff[BUFFER_SIZE];
	ssize_t	n;
	
	if (buffer[0] || !this->bodySize)
	{
		if (!SendBuffer())
			updateStatusCode(500);
	}
	if (this->bytesSent == this->bodySize)
	{
		closeFile("StaticFileFD");
		if (icanRead || icanReadListing)
			DeleteStaticFile(FileName);
		if (this->request.at("connected").toBool())
		{
			event.setPollEvent(POLLIN);
			event.nextEvent(READREQUEST, json());
		}
		else
			event.remove();
		return ;
	}
	if (this->arryFilesO["StaticFileFD"] < 0)
	{
		this->arryFilesO["StaticFileFD"] = event.open(FileName.c_str(), O_RDONLY, 0644);
		if (this->arryFilesO["StaticFileFD"] < 0)
			updateStatusCode(500);
		this->filesToCloseJ["StaticFileFD"];
	}
	n = read(this->arryFilesO["StaticFileFD"], buff, BUFFER_SIZE);
	if (n < 0)
	{
		trackedFiles();
		updateStatusCode(500);
	}
	this->buffer.append(buff, n);
	if (!SendBuffer())
		updateStatusCode(500);
	if (this->bytesSent < this->bodySize)
	{
		request["Object"] = toJson();
		event.requeue();
	}
	else
	{
		if (icanRead || icanReadListing)
			DeleteStaticFile(FileName);
		if (this->request.at("connected").toBool())
		{
			event.setPollEvent(POLLIN);
			event.nextEvent(READREQUEST, json());
		}
		else
			event.remove();
	}
}


int	Response::readStaticFileForSession(std::string FileName)
{
	char		buff[BUFFER_SIZE];
	struct stat	ss;
	ssize_t		n;
	
	if (this->arryFilesO[FileName.c_str()] < 0)
	{
		if (stat(this->request.at("reqBody").toJson().at("nameFile").toString().c_str(), &ss))
			updateStatusCode(500);
		bodySize = ss.st_size;
		this->arryFilesO[FileName.c_str()] = event.create(this->request.at("reqBody").toJson().at("nameFile").toString().c_str(), O_RDONLY, 0644);
		if (this->arryFilesO[FileName.c_str()] < 0)
			updateStatusCode(500);
		this->filesToCloseJ[FileName];
	}
	n = read(this->arryFilesO[FileName.c_str()], buff, BUFFER_SIZE);
	if (n < 0)
	{
		if (sessions.find(Cookie) != sessions.end())
			sessions.erase(Cookie);
		trackedFiles();
		updateStatusCode(500);
	}
	this->buffer.append(buff, n);
	this->bytesSent += n;
	splitInfo();
	if (this->bytesSent != this->bodySize || !n)
	{
		request["Object"] = toJson();
		event.requeue();
		return (1);
	}
	else
	{
		bodySize = 0;
		buffer.clear();
	}
	return(0);
}


int	Response::findQuery(std::string real, std::string &newstr)
{
	struct stat	s;
	std::string	str;
	size_t		index = 0;

	index = real.find('?', 1);
	if (index != std::string::npos)
    	str = real.substr(0, index);
    while (index <= real.size())
    {
		if (stat(str.c_str(), &s))
			return (0);
        if (!S_ISDIR(s.st_mode))
		{
			newstr = str;
			if (str.size() == real.size())
				return (index);
            return (index + 1);
		}
		if (str.size() == real.size())
			return (0);
        index = real.find('?', index + 1);
		if (index == std::string::npos)
        	index = real.size();
        str = real.substr(0, index);
    }
	return (0);
}

void	Response::searchForAnyQuary(size_t size, size_t index)
{
	if (!size)
	{
		size = this->path.find('?', index + 1);
		if (size != std::string::npos)
			size++;
	}
	if (size != std::string::npos)
	{
		this->Query_string = this->path.substr(size, this->path.size() - size);
		if (size)
			size--;
		if (index < size)
			this->Path_info = this->path.substr(index, size - index);
	}
	else
		this->Path_info = this->path.substr(index, this->path.size() - index);
}

void	Response::parsPath(void)
{
	struct stat		s;
	std::string		str;
	size_t			index = 0;
	size_t			size = 0;

	size = findQuery(this->path, str);
	index = this->path.find('/', 1);
	if (index != std::string::npos && !size)
    	str = this->path.substr(0, index);
    while (index <= this->path.size() && !size)
    {
		if (stat(str.c_str(), &s))
			return (findExtensions(this->path));
        if (!S_ISDIR(s.st_mode))
            break ;
		if (str.size() == this->path.size())
			return ;
        index = this->path.find('/', index + 1);
		if (index == std::string::npos)
        	index = this->path.size();
        str = this->path.substr(0, index);
    }
	if (index != std::string::npos)
		searchForAnyQuary(size, str.size());
	findExtensions(str);
}


void	Response::isPathSafe(void)
{
	if (this->path.find("/../") == std::string::npos
		&& this->path.find("/..") == std::string::npos)
		return ;
	updateStatusCode(403);
}

std::string	Response::findCookie(std::string cookies)
{
	std::stringstream	ss(cookies);
	std::string			buff;
	std::string			value;
	size_t				i;

	while (std::getline(ss, buff, ';'))
	{
		i = 0;
		while (buff[i] && (buff[i] == ' ' || buff[i] == '\t'))
			i++;
		buff.erase(0, i);
		if (this->sessions.find(buff) != this->sessions.end())
			value = buff;
		else
		{
			if (Cookie[0])
				Cookie += '\x1E';
			Cookie += buff + "; Max-Age=0";
		}
	}
	return (value);
}

int	Response::searchInMap(void)
{
	size_t						i = 0;
	std::vector<std::string>	Stimeout;
	unsigned long				timeout = time(NULL);
	std::string					str = this->request.at("headers").toJson().at("cookie").toString();
	
	str = findCookie(str);
	if (str[0])
	{
		std::map<std::string, json>::iterator it = this->sessions.begin();
		while (it != this->sessions.end())
		{
			if (it->second.at("Session_timeout").toULong() <= timeout)
				Stimeout.push_back(it->first);
			it++;
		}
		while (i < Stimeout.size())
		{
			sessions.erase(Stimeout[i]);
			i++;
		}
		if (this->sessions.find(str) == this->sessions.end())
		{
			if (Cookie[0])
				Cookie += "; \x1E";
			Cookie += str + "; Max-Age=0";
			return (0);
		}
		if (Cookie[0])
			Cookie += "; \x1E";
		Cookie += str;
		return (1);
	}
	return (0);
}

void	Response::splitInfo()
{
	size_t								pos;
	size_t								size = this->blue_print.conf.keyWord.size();
	std::string							key;
	std::string							str;
	std::stringstream					ss(buffer);
	std::vector<std::string>::iterator it;

	while (std::getline(ss, str, '&'))
	{
		pos = str.find("=");
		if (pos != std::string::npos)
		{
			key = str.substr(0, pos);
			it = std::find(this->blue_print.conf.keyWord.begin(), this->blue_print.conf.keyWord.end(), key);
			if (it != this->blue_print.conf.keyWord.end())
				sessions[Cookie][key] = str.substr(pos + 1, str.size() - (pos + 1));
			else if (!size && key != "password")
				sessions[Cookie][key] = str.substr(pos + 1, str.size() - (pos + 1));
		}
	}
}

int	Response::fillinfo(void)
{
	std::string	olCookie = Cookie;
	if (olCookie[0])
		olCookie += '\x1E';
	this->Cookie.clear();
	this->Cookie += "SID=";
	this->Cookie += generateRandom(10);
	this->sessions[this->Cookie];
	size_t						i = 0;
	std::vector<std::string>	Stimeout;
	unsigned long				timeout = time(NULL);
	this->sessions[this->Cookie]["Session_timeout"] = timeout + SESSION_TIMEOUT;
	std::map<std::string, json>::iterator	it = this->sessions.begin();
	if (readStaticFileForSession("StaticFileFD"))
		return (1);
	while (it != this->sessions.end())
	{
		if (it->second["Session_timeout"].toULong() <= timeout)
			Stimeout.push_back(it->first);
		it++;
	}
	while (i < Stimeout.size())
	{
		sessions.erase(Stimeout[i]);
		i++;
	}
	Cookie.insert(0, olCookie);
	return (0);
}

int	Response::checkfile(void)
{
	std::vector<std::string>::iterator	it = std::find(this->blue_print.conf.auth.begin(), this->blue_print.conf.auth.end(), path);

	if (it == this->blue_print.conf.auth.end())
		return (0);
	if (*it != this->blue_print.conf.auth[0] && this->request.at("method").toString() == "GET")
	{
		if (searchInMap())
			return (1);
		this->location = this->blue_print.conf.auth[0];
		location.erase(0, blue_print.conf.root.size());
		location.insert(0, OldPath);
		updateStatusCode(302);
	}
	if (*it == this->blue_print.conf.auth[0])
	{
		it++;
		if (searchInMap())
		{
			this->bodySize = 0;
			this->location = *it;
			location.erase(0, blue_print.conf.root.size());
			location.insert(0, OldPath);
			updateStatusCode(302);
		}
		if (this->request.at("method").toString() == "POST")
		{
			srand(time(NULL));
			if (fillinfo())
				return (1);
			this->bodySize = 0;
			this->bytesSent = 0;
			this->location = *it;
			location.erase(0, blue_print.conf.root.size());
			location.insert(0, OldPath);
			updateStatusCode(302);
		}
	}
	return (1);
}

void	Response::getContentFile(void)
{
	if (this->type == ISFILE)
	{
		checkfile();
		if (!env || this->extension[0] == '\0')
		{
			if (access(path.c_str(), R_OK))
				updateStatusCode(403);
			readStaticFile(this->path);
		}
		else
		{
			char	*arv[] =
			{
				(char *)this->blue_print.conf.cgi[this->extension].c_str(),
				(char *)this->cgiFile.c_str(), NULL
			};
			if (access(arv[0], X_OK))
				updateStatusCode(403);
			this->arv = arv;
			this->bodySize = 0;
			executCgi(*this);
		}
	}
	else
	{
		if (this->path[this->path.size() - 1] != '/')
			this->path += "/";
		listDir();
		return ;
	}
}

int	Response::pathType(void)
{
	struct stat	s;
	
	findLocation(*this);
	if (request.find("Object") != this->request.end())
		return (0);
	this->path.insert(0, this->blue_print.conf.root);
	path = removeExtraS(path);
	OldPath = removeExtraS(OldPath);
	parsPath();
	if (stat(this->path.c_str(), &s))
		return (1);
	if (S_ISDIR(s.st_mode))
	{
		this->type = ISDIRE;
		if (this->path[this->path.size() - 1] != '/')
			this->path += "/";
		return (1);
	}
	this->type = ISFILE;
	this->bodySize = s.st_size;
	return (1);
}

std::string	Response::getContentLength(void)
{
	std::stringstream	ss;

	ss << this->bodySize;
	return ("Content-Length: " + ss.str() + "\r\n");
}

std::string Response::getDate(void)
{
    std::time_t	now = std::time(NULL);
    char		buff[100];
    std::tm		*gmt = std::gmtime(&now);
	std::string	date;

    std::strftime(buff, sizeof(buff), "%a, %d %b %Y %H:%M:%S GMT", gmt);
	date = buff;
	date += "\r\nServer: MyServer/0.1";
    return (date);
}

std::string	Response::getContentType(void)
{
	std::map<std::string, std::string> mimeTypes;

	if ((this->type == ISFILE || bodySize)
			&& request.at("method").toString() == "GET"
			&& this->contentType[0] == '\0')
	{
		mimeTypes[".html"] = "text/html";
		mimeTypes[".htm"]  = "text/html";
		mimeTypes[".css"]  = "text/css";
		mimeTypes[".txt"]  = "text/plain";
		mimeTypes[".csv"]  = "text/csv";
		mimeTypes[".xml"]  = "application/xml";
		mimeTypes[".js"]   = "application/javascript";
		mimeTypes[".png"]  = "image/png";
		mimeTypes[".jpg"]  = "image/jpeg";
		mimeTypes[".jpeg"] = "image/jpeg";
		mimeTypes[".gif"]  = "image/gif";
		mimeTypes[".bmp"]  = "image/bmp";
		mimeTypes[".svg"]  = "image/svg+xml";
		mimeTypes[".ico"]  = "image/x-icon";
		mimeTypes[".mp4"]  = "video/mp4";
		mimeTypes[".webp"] = "image/webp";
		mimeTypes[".pdf"]  = "application/pdf";
		mimeTypes[".doc"]  = "application/msword";
		mimeTypes[".docx"] = "application/vnd.openxmlformats-officedocument.wordprocessingml.document";
		mimeTypes[".xls"]  = "application/vnd.ms-excel";
		mimeTypes[".xlsx"] = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet";
		mimeTypes[".ppt"]  = "application/vnd.ms-powerpoint";
		mimeTypes[".pptx"] = "application/vnd.openxmlformats-officedocument.presentationml.presentation";
		if (mimeTypes.find(this->extension) != mimeTypes.end())
			return ("Content-Type: " + mimeTypes[this->extension] + "\r\n");
		return ("Content-Type: application/octet-stream\r\n");
	}
	return ("Content-Type: "+ this->contentType + "\r\n");
}

void	Response::DeleteStaticFile(std::string fileName)
{
	if (event.unlink(fileName))
		updateStatusCode(403);
	if (!this->status_code)
		this->status_code = 204;
}

void	Response::Delete(void)
{
	if (this->type == ISDIRE)
		updateStatusCode(403);
	else if (this->type == ISFILE)
	{
		if (checkfile())
		{
			if (this->request.at("connected").toBool())
			{
				event.setPollEvent(POLLIN);
				event.nextEvent(READREQUEST, json());
			}
			else
				event.remove();
			return ;
		}
		if (this->extension[0] != '\0' && env)
		{
			char	*arv[] =
			{
				(char *)this->blue_print.conf.cgi[this->extension].c_str(),
				(char *)this->cgiFile.c_str(), NULL
			};
			if (access(arv[0], X_OK))
				updateStatusCode(403);
			this->arv = arv;
			this->bodySize = 0;
			executCgi(*this);
		}
		else
		{
			if (!this->blue_print.conf.deleteStatic)
				updateStatusCode(403);
			DeleteStaticFile(this->path);
			this->bodySize = 0;
			if (!SendBuffer())
				updateStatusCode(500);
			if (this->request.at("connected").toBool())
			{
				event.setPollEvent(POLLIN);
				event.nextEvent(READREQUEST, json());
			}
			else
				event.remove();
		}
	}
}

void	Response::postInDir(void)
{
	if (this->blue_print.conf.uploadDir[0] && this->blue_print.conf.uploadDir[this->blue_print.conf.uploadDir.size() - 1] != '/')
		this->blue_print.conf.uploadDir += "/";
	if (removeExtraS(this->blue_print.conf.root + this->blue_print.conf.uploadDir) != this->path)
	{
		DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
		updateStatusCode(403);
	}
	else
	{
		if (request.at("headers").toJson().find("content-type") != request.at("headers").toJson().end())
			path.append("file[" + generateRandom(10) + request.at("ipClient").toString() + "]" + determinExtension(request.at("headers").toJson().at("content-type").toString()));
		else
			path.append("file[" + generateRandom(10) + request.at("ipClient").toString() + "]" + determinExtension(""));
		type = 0;
		PosteStaticFile();
	}
}

void	Response::PostMethod(void)
{
	if (this->type == ISFILE)
	{
		if (checkfile())
		{
			if (this->request.at("connected").toBool())
			{
				event.setPollEvent(POLLIN);
				event.nextEvent(READREQUEST, json());
			}
			else
				event.remove();
		}
		else if (this->extension[0] != '\0' && env)
		{
			if (!this->blue_print.conf.upload)
			{
				DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
				updateStatusCode(403);
			}
			char	*arv[] =
			{
				(char *)this->blue_print.conf.cgi[this->extension].c_str(),
				(char *)this->cgiFile.c_str(), NULL
			};
			if (access(arv[0], X_OK))
				updateStatusCode(403);
			this->arv = arv;
			this->bodySize = 0;
			executCgi(*this);
		}
		else
		{
			DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
			updateStatusCode(400);
		}
	}
	else
		postInDir();
}

void	Response::parsURL(void)
{
	std::stringstream	ss;

	isPathSafe();
	if (!pathType())
		return ;
	if (this->blue_print.conf.URL[0] && this->blue_print.conf.URL != this->path)
	{
		if (this->blue_print.conf.status != 301 && this->blue_print.conf.status != 302)
			updateStatusCode(501);
		this->status_code = this->blue_print.conf.status;
		this->location = this->blue_print.conf.URL;
		ss << this->blue_print.conf.status;
		throw std::runtime_error(ss.str());
	}
	if (!(this->blue_print.conf.methods & this->request.at("request_methodL").toLong()))
		updateStatusCode(405);
	if (!this->blue_print.conf.cgi.empty() && this->extension[0] != '\0'
		&& blue_print.conf.cgi.find(extension) != blue_print.conf.cgi.end())
	{
		if (!type)
			this->type = ISFILE;
		if (this->type == ISFILE)
			Evariable	test(*this);
	}
	else if (type == ISFILE && (Path_info[0] || Query_string[0]))
		updateStatusCode(404);
}

void	Response::checkDirUpload(void)
{
	std::string	str;
	std::string	newpath;

	if (this->blue_print.conf.uploadDir[0] && this->blue_print.conf.uploadDir[this->blue_print.conf.uploadDir.size() - 1] != '/')
		this->blue_print.conf.uploadDir += "/";
	newpath = removeExtraS(this->blue_print.conf.root + this->blue_print.conf.uploadDir);
	str = this->path.substr(0, newpath.size());
	if (newpath != str)
	{
		DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
		updateStatusCode(403);
	}
}

void	Response::verifyStaticFile(void)
{
	std::string	requestCookie = findCookie(this->request.at("headers").toJson().at("cookie").toString());

	if (path == this->blue_print.conf.toDelete_session)
	{
		if (requestCookie[0])
		{
			Cookie.clear();
			this->sessions.erase(requestCookie);
		}
		this->location = this->blue_print.conf.auth[0];
		location.erase(0, blue_print.conf.root.size());
		location.insert(0, OldPath);
		this->bodySize = 0;
		updateStatusCode(302);
		return ;
	}
	checkDirUpload();
	if (!this->blue_print.conf.upload)
	{
		DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
		updateStatusCode(403);
	}
}

void	Response::eventRequeue(void)
{
	if (this->bodySize == this->request.at("reqBody").toJson().at("max_size").toULong())
	{
		trackedFiles();
		this->bodySize = 0;
		this->status_code = 201;
		this->location = removeExtraS(blue_print.wayPoint + "/" + this->path.substr(blue_print.conf.root.size()));
		this->path = this->request.at("reqBody").toJson().at("nameFile").toString();
		DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
		if (!SendBuffer())
			updateStatusCode(500);
		if (this->request.at("connected").toBool())
		{
			event.setPollEvent(POLLIN);
			event.nextEvent(READREQUEST, json());
		}
		else
			event.remove();
		return ;
	}
	request["Object"] = toJson();
	event.requeue();
}

void	Response::PosteStaticFile(void)
{
	ssize_t		num;
	char		buff[BUFFER_SIZE];
	
	verifyStaticFile();
	if (this->arryFilesO["StaticFileFDP"] < 0)
	{
		this->arryFilesO["StaticFileFDP"] = event.open(this->path.c_str(), O_RDWR | O_CREAT | O_TRUNC, 0644);
		if (this->arryFilesO["StaticFileFDP"] < 0)
		{
			DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
			updateStatusCode(500);
		}
		this->filesToCloseJ["StaticFileFDP"];
		this->arryFilesO["requestBodyFD"] = event.create(this->request.at("reqBody").toJson().at("nameFile").toString().c_str(), O_RDONLY, 0644);
		if (this->arryFilesO["requestBodyFD"] < 0)
		{
			closeFile("StaticFileFDP");
			DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
			updateStatusCode(500);
		}
		this->filesToCloseJ["requestBodyFD"];
	}
	num = read(this->arryFilesO["requestBodyFD"], buff, BUFFER_SIZE);
	if (num < 0)
	{
		trackedFiles();
		DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
		updateStatusCode(500);
	}
	this->bodySize += num;
	if (write(this->arryFilesO["StaticFileFDP"], buff, num) < 0)
	{
		trackedFiles();
		DeleteStaticFile(this->request.at("reqBody").toJson().at("nameFile").toString());
		updateStatusCode(500);
	}
	eventRequeue();
}

void	Response::otherCookies(std::string &header)
{
	std::string	value;
	std::string			buff;
	size_t				i = 0;

	if (!Cookie[0])
		findCookie(request.at("headers").toJson().at("cookie").toString());
	std::stringstream	ss(Cookie);
	while (std::getline(ss, buff,  '\x1E'))
	{
		i = 0;
		while (buff[i] && (buff[i] == ' ' || buff[i] == '\t'))
			i++;
		buff.erase(0, i);
		header += "Set-Cookie: " + buff + "\r\n";
	}
}

std::string	Response::generateHttpHeaders()
{
	std::stringstream	ss;
	std::string			headers;

	if (!this->status_code)
		this->status_code = 200;
	headers = ' ' + getStatusText(*this) + "\r\n";
	ss << this->status_code;
	headers.insert(0, "HTTP/1.0 " + ss.str());
	if (this->location[0])
		headers += "Location: " + this->location + "\r\n";
	headers += "Date: " + getDate() + "\r\n";
	if (this->status_code != 204)
	{
		headers += getContentType();
		headers += getContentLength();
	}
	if (this->Cookie[0] && !this->request.at("headers").toJson().at("cookie").toString()[0])
		headers += "Set-Cookie: " + this->Cookie + "\r\n";
	else if (request.at("headers").toJson().at("cookie").toString()[0])
		otherCookies(headers);
	if (request.at("connected").toBool())
		headers += "Connection: keep-alive\r\n";
	else
		headers += "Connection: close\r\n";
	headers += emptyLine;
	bodySize += headers.size();
	return (headers);
}

void	Response::treatExFilAndDer(void)
{
	if (this->request.at("method").toString() == "GET")
		getContentFile();
	else if (this->request.at("method").toString() == "DELETE")
		Delete();
	else if (this->request.at("method").toString() == "POST")
		PostMethod();
	else
		updateStatusCode(405);
}

void	EventManager::Event::sendResponse(json &input){
	int			pevent = getRevent();

	if (pevent & (POLLERR | POLLHUP))
		return (mark(), remove());
	if (!(pevent & POLLOUT))
		return (postpone());
	if (input.at("method").toString() == "GET")
		input["request_methodL"] = GET;
	else if (input.at("method").toString() == "DELETE")
		input["request_methodL"] = DELETE;
	else if (input.at("method").toString() == "POST")
		input["request_methodL"] = POST;
	Response	response(input, getConfig().servers.back(), getSessions(), *this);
}

Response::Response(json &jsonValue, std::map<std::string, json> &sess, EventManager::Event &ev) : sessions(sess), event(ev), request(jsonValue)
{
	toValue(jsonValue.at("Object").toJson());
}

void	EventManager::Event::pipeWrite(json &input)
{
	try
	{
		int	pevent = getRevent();
		
		if (input.empty())
			input = getData();
		if (input.at("reqBody").toJson().find("max_size") == input.at("reqBody").toJson().end())
			input.at("reqBody").toJson()["max_size"] = 0UL;
		Response	response(input, this->getSessions(), *this);
		if (!response.event.isOk(response.request.at("index").toULong()))
			return (response.event.remove(), response.event.removeCGIEvent(response.request.at("index").toULong()));
		if (pevent & (POLLERR | POLLHUP))
			return (remove(), removeCGIEvent(response.request.at("index").toULong()));
		if (!(pevent & POLLOUT))
			return (postpone());
		writToCGI(response);
	}
	catch(const std::exception& e)
	{
		
	}
}

void	EventManager::Event::pipeRead(json &input)
{
	int	pevent = getRevent();

	if (input.empty())
		input = getData();
	if (input.find("headers") == input.end())
		input["headers"] = json(std::pair<std::string, JsonValue>("connection", JsonValue("close")));
	if (input.at("headers").toJson().find("content-length") == input.at("headers").toJson().end())
		input.at("headers").toJson()["content-length"] = "0";
	Response	response(input, this->getSessions(), *this);
	if (!response.event.isOk(response.request.at("index").toULong()))
			return (response.event.remove(), response.event.removeCGIEvent(response.request.at("index").toULong()));
	if (pevent & (POLLERR))
		return (mark(), remove());
	if (!(pevent & (POLLIN | POLLHUP)))
		return (postpone());
	try
	{
		ReadCgiOutput(response);
	}
	catch(const std::exception& e)
	{

	}
}

void	Response::fillOtherHeaders(void)
{
	if (this->request.find("headers") == this->request.end())
		this->request["headers"] = json(std::pair<std::string, JsonValue>("connection", JsonValue("close")));
	if (this->request.at("headers").toJson().find("cookie") == this->request.at("headers").toJson().end())
		this->request.at("headers").toJson()["cookie"] = "";
	if (this->request.at("status").toLong() != 200)
		updateStatusCode(this->request.at("status").toLong());
	if (this->request.find("Object") == this->request.end())
		this->path = this->request.at("path").toString();
}

void	Response::treatException(const std::exception &e)
{
	if (this->status_code != 302 && this->status_code != 301)
		this->buffer = generateHttpErrorPage(e.what());
	if (this->buffer[0])
		this->bodySize = this->buffer.size();
	else
		this->bodySize = 0;
	if (sendStatus)
		SendBuffer();
	if (env && this->status_code != 501)
		free();
	if ((this->status_code == 302 || this->status_code == 301)
		&& (this->request.at("connected").toBool()))
	{
		event.setPollEvent(POLLIN);
		event.nextEvent(READREQUEST, json());
	}
	else
		event.remove();
}

Response::Response(json &req, Block blue_print, std::map<std::string, json>	&sess, EventManager::Event &event) : sessions(sess), event(event), request(req)
{
	(void)blue_print;
	try
	{
		setResponseMembers();
		fillOtherHeaders();
		if (checkStatusCode(status_code) && timeOut)
			updateStatusCode(status_code);
		if (icanRead)
		{
			this->path = this->request.at("reqBody").toJson().at("nameFile").toString() + ".Buff";
			readStaticFile(this->path);
			return ;
		}
		this->blue_print = event.getHost(request.at("serverIndex").toULong());
		parsURL();
		if (!this->type)
		{
			if (this->request.at("method").toString() == "POST")
				PosteStaticFile();
			else if (this->request.at("method").toString() == "GET" || this->request.at("method").toString() == "DELETE")
				updateStatusCode(404);
			else
				updateStatusCode(405);
		}
		else
			treatExFilAndDer();
	}
	catch (const std::exception &e)
	{
		removeHeaders = false;
		emptyLine = "\r\n";
		treatException(e);
	}
}

Response::~Response(void)
{
}
