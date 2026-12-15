#include "CgiProcess.hpp"

void    killprogram(Response &response)
{
	response.event.wait(NULL);
}

void	closeFile(Response &response, std::string name)
{
	std::vector<std::string>			filesToClose = response.filesToCloseJ.getKeys();
	std::vector<std::string>::iterator	it = std::find(filesToClose.begin(), filesToClose.end(), name);

	if (response.arryFilesO[name] >= 0)
		response.event.close(response.arryFilesO[name]);
	response.arryFilesO[name] = -1;
	if (it != filesToClose.end())
		filesToClose.erase(it);
}

void	deleteBodyFile(Response &response, std::string name)
{
	if (response.event.unlink(name))
	{
		response.removeHeaders = false;
		response.status_code = 403;
		response.icanRead = false;
		response.timeOut = 1;
		response.emptyLine = "\r\n";
		response.request["Object"] = response.toJson();
		response.event.remove();
		response.event.removeCGIEvent(response.request.at("index").toULong());
		response.event.shutDownPipes(response.request.at("index").toULong());
		response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
		response.event.setPollEvent(POLLOUT);
		throw std::runtime_error("403");
	}
}

void	throwProgramError(Response &response)
{
	response.removeHeaders = false;
	response.bodySize = 0;
	response.icanRead = false;
	response.timeOut = 1;
	response.emptyLine = "\r\n";
	response.status_code = 500;
	closeFile(response, "requestBodyFD");
	deleteBodyFile(response, response.request.at("reqBody").toJson().at("nameFile").toString());
	killprogram(response);
	response.request["Object"] = response.toJson();
	response.event.remove();
	response.event.removeCGIEvent(response.request.at("index").toULong());
	response.event.shutDownPipes(response.request.at("index").toULong());
	response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
	response.event.setPollEvent(POLLOUT);
	throw std::runtime_error("500");
}

void	removeTrakingFile(Response &response, std::string name)
{
	response.arryFilesO[name] = -1;
	response.filesToCloseJ.erase(name);
}

void	trackedFiles(Response &response)
{
	std::vector<std::string>				filesToClose = response.filesToCloseJ.getKeys();
	std::map<std::string, int>::iterator	it;
	size_t									i = 0;

	while (i < filesToClose.size())
	{
		it = response.arryFilesO.find(filesToClose[i]);
		if (it != response.arryFilesO.end())
		{
			if (it->second >= 0)
				response.event.close(it->second);
			it->second = -1;
		}
		i++;
	}
	response.filesToCloseJ.clear();
}

void	writeToBuffer(Response &response, std::string buff)
{
	ssize_t	n = write(response.arryFilesO["cgiOutputFD"], buff.c_str(), buff.size());
	if (n < 0)
	{
		response.icanRead = false;
		response.emptyLine = "\r\n";
		response.status_code = 500;
		response.timeOut = 1;
		response.removeHeaders = false;
		killprogram(response);
		closeFile(response, "cgiOutputFD");
		response.request["Object"] = response.toJson();
		response.event.remove();
		response.event.removeCGIEvent(response.request.at("index").toULong());
		response.event.shutDownPipes(response.request.at("index").toULong());
		response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
		response.event.setPollEvent(POLLOUT);
		throw std::runtime_error("500");
	}
	response.removeHeaders = true;
	response.bodySize += n;
}

void	checkStatusCode(Response &response)
{
	if (response.status_code == 500)
	{
		response.icanRead = false;
		response.removeHeaders = false;
		response.timeOut= true;
		response.emptyLine = "\r\n";
		response.request["Object"] = response.toJson();
		response.event.remove();
		response.event.removeCGIEvent(response.request.at("index").toULong());
		response.event.shutDownPipes(response.request.at("index").toULong());
		response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
		response.event.setPollEvent(POLLOUT);
		throw std::runtime_error("500");
	}
}

void	readingFromBufferFile(Response &response, char *buff, ssize_t &n)
{
	struct stat	ss;
	std::string	str;

    n = read(response.arryFilesO["first_arryFdIN"], buff, BUFFER_SIZE);
	if (n < 0)
	{
		response.icanRead = false;
		response.emptyLine = "\r\n";
		response.removeHeaders = false;
		response.timeOut = 1;
		response.status_code = 500;
		killprogram(response);
		closeFile(response, "cgiOutputFD");
		response.request["Object"] = response.toJson();
		response.event.remove();
		response.event.removeCGIEvent(response.request.at("index").toULong());
		response.event.shutDownPipes(response.request.at("index").toULong());
		response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
		response.event.setPollEvent(POLLOUT);
		throw std::runtime_error("500");
	}
	if (!n)
	{
		str = response.request.at("reqBody").toJson().at("nameFile").toString() + ".Buff";
		int returnValue = stat(str.c_str(), &ss);
		response.normalSize = ss.st_size;
		if (!response.normalSize || returnValue == -1)
		{
			response.status_code = 502;
			response.icanRead = false;
			response.timeOut = 1;
			response.emptyLine = "\r\n";
			response.removeHeaders = false;
			killprogram(response);
			response.request["Object"] = response.toJson();
			response.event.remove();
			response.event.removeCGIEvent(response.request.at("index").toULong());
			response.event.shutDownPipes(response.request.at("index").toULong());
			response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
			response.event.setPollEvent(POLLOUT);
			throw std::runtime_error("502");
		}
	}
}

void	setAfterOuteput(Response &response)
{
	response.icanRead = true;
	response.emptyLine = "";
	closeFile(response, "cgiOutputFD");
	response.request["Object"] = response.toJson();
	response.event.remove();
	response.event.removeCGIEvent(response.request.at("index").toULong());
	response.event.shutDownPipes(response.request.at("index").toULong());
	response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
	response.event.setPollEvent(POLLOUT);
}

void    ReadCgiOutput(Response &response)
{
    char		buff[BUFFER_SIZE];
    ssize_t		n = 0;
    std::string	str;

	checkStatusCode(response);
	if (response.arryFilesO["cgiOutputFD"] < 0)
	{
		str = response.request.at("reqBody").toJson().at("nameFile").toString() + ".Buff";
		response.arryFilesO["cgiOutputFD"] = response.event.create(str, O_RDWR | O_CREAT | O_TRUNC, 0644);
		if (response.arryFilesO["cgiOutputFD"] < 0)
		{
			response.icanRead = false;
			response.emptyLine = "\r\n";
			response.timeOut = 1;
			response.status_code = 500;
			response.removeHeaders = false;
			killprogram(response);
			response.request["Object"] = response.toJson();
			response.event.remove();
			response.event.removeCGIEvent(response.request.at("index").toULong());
			response.event.shutDownPipes(response.request.at("index").toULong());
			response.event.createLinkEvent(response.request.at("index").toULong(), response.request);
			response.event.setPollEvent(POLLOUT);
			throw std::runtime_error("500");
		}
		response.filesToCloseJ["cgiOutputFD"];
	}
	readingFromBufferFile(response, buff, n);
	str.clear();
	str.append(buff, n);
	writeToBuffer(response, str);
	if (response.bodySize == response.normalSize)
	{
		setAfterOuteput(response);
		return ;
	}
	response.request["Object"] = response.toJson();
	response.event.requeue();
}

void	writeTo(Response &response, std::string buffer)
{
	ssize_t	n = write(response.arryFilesO["second_arryFdOU"], buffer.c_str(), buffer.size());
	if (n < 0)
		throwProgramError(response);
	response.bodySize += n;
}

void	setAfterWritToCGI(Response &response)
{
	response.bodySize = 0;
	response.normalSize = 0;
	response.emptyLine = "";
	if (response.arryFilesO["requestBodyFD"] >= 0)
	{
		closeFile(response, "requestBodyFD");
		deleteBodyFile(response, response.request.at("reqBody").toJson().at("nameFile").toString());
	}
	response.request["Object"] = response.toJson();
	response.event.remove();
	response.event.removeCGIEvent(response.request.at("index").toULong());
}

void writToCGI(Response &response)
{
	char		buff[BUFFER_SIZE];
	std::string	str;
	ssize_t		n;
	struct stat ss;

	if (response.arryFilesO["requestBodyFD"] < 0)
	{
		response.arryFilesO["requestBodyFD"] = response.event.create(response.request.at("reqBody").toJson().at("nameFile").toString(), O_RDONLY | O_CREAT, 0644);
		if (stat(response.request.at("reqBody").toJson().at("nameFile").toString().c_str(), &ss))
			throwProgramError(response);
		if (response.arryFilesO["requestBodyFD"] < 0)
			throwProgramError(response);
		response.filesToCloseJ["requestBodyFD"];
		response.normalSize = ss.st_size;
	}
	n = read(response.arryFilesO["requestBodyFD"], buff, BUFFER_SIZE);
	if (n < 0)
		throwProgramError(response);
	str.append(buff, n);
	writeTo(response, str);
	if (response.bodySize == response.request.at("reqBody").toJson().at("max_size").toULong())
	{
		setAfterWritToCGI(response);
		return ;
	}
	response.request["Object"] = response.toJson();
	response.event.requeue();
}

void	initFileTracking(Response &response, std::string name, int fd)
{
	response.arryFilesO[name] = fd;
	response.filesToCloseJ[name];
}

void	initPipe(Response &response)
{
	int first_arryFd[2];
	int second_arryFd[2];

	if (response.event.pipe(first_arryFd) < 0)
	{
		response.removeHeaders = false;
		response.icanRead = false;
		response.timeOut = 1;
		response.emptyLine = "\r\n";
		throw std::runtime_error("500");
	}
	initFileTracking(response, "first_arryFdIN", first_arryFd[0]);
	initFileTracking(response, "first_arryFdOU", first_arryFd[1]);
	if (response.event.pipe(second_arryFd) < 0)
	{
		response.icanRead = false;
		response.emptyLine = "\r\n";
		response.removeHeaders = false;
		response.timeOut = 1;
		trackedFiles(response);
		throw std::runtime_error("500");
	}
	initFileTracking(response, "second_arryFdIN", second_arryFd[0]);
	initFileTracking(response, "second_arryFdOU", second_arryFd[1]);
}

void	free(Response &response)
{
	size_t	i = 0;

	while (response.env && response.env[i])
	{
		delete[] response.env[i];
		i++;
	}
	if (response.env)
		delete[] response.env;
	response.env = NULL;
}

void	failure(Response &response)
{
	trackedFiles(response);
	std::exit(1);
}

void    executCgi(Response &response)
{
	size_t		pos = response.path.rfind('/');
	std::string	dir = response.path.substr(0, pos);

	initPipe(response);
	response.pid = response.event.fork();
	if (response.request.find("reqBody") == response.request.end())
		response.request["reqBody"] = json(std::pair<std::string, JsonValue>("nameFile", JsonValue(TMP + generateRandom(10) + response.event.getData().at("ip").toString() + ".body")));
	if (response.pid < 0)
	{
		response.icanRead = false;
		response.emptyLine = "\r\n";
		response.removeHeaders = false;
		response.timeOut = 1;
		trackedFiles(response);
		throw std::runtime_error("500");
	}
	if (!response.pid)
	{
		if (chdir(dir.c_str()))
			failure(response);
		if (dup2(response.arryFilesO["first_arryFdOU"], 1) < 0)
			failure(response);
		if (dup2(response.arryFilesO["second_arryFdIN"], 0) < 0)
			failure(response);
		close(2);
		trackedFiles(response);
		execve(response.blue_print.conf.cgi[response.extension].c_str(), response.arv, response.env);
		std::exit(1);
	}
	else
	{
		closeFile(response, "first_arryFdOU");
		closeFile(response, "second_arryFdIN");
		free(response);
	}
	response.event.setCGIEventCounter();
	response.event.setPollEvent(0);
	response.request["Object"] = response.toJson();
	response.request["index"] = response.event.getIndex();
	response.request["fd"] = response.arryFilesO["second_arryFdOU"];
	response.event.pop(response.arryFilesO["second_arryFdOU"]);
	response.event.addEvent(PIPEIN, response.request);
	response.bodySize = 0;
	response.normalSize = 0;
	response.emptyLine = "";
	response.request["Object"] = response.toJson();
	response.request["fd"] = response.arryFilesO["first_arryFdIN"];
	response.event.pop(response.arryFilesO["first_arryFdIN"]);
	response.event.addEvent(PIPEOUT, response.request);
}
