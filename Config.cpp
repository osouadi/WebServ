#include "blue_prints.hpp"

int Config::shouldReturn = 0;

static void	applyDirective(int& num, Config& conf, vector<string> values, string &nameBlock)
{
	switch (num)
	{
		case LISTEN:
			if (values.size() !=  1)
				throw runtime_error("Wrong values number");
			conf.parseListen(values[0]);
			break;
		case ROOT:
			if (values.size() !=  1)
				throw runtime_error("Wrong values number");
			if (values[0][0] != '/')
				throw runtime_error("No / prefix");
			conf.root = removeExtraS(values[0]);
			break;
		case INDEX:
			for (size_t i = 0; i < values.size(); i++)
			{
				if (values[i][0] != '/')
					throw runtime_error("No / prefix");
				values[i] = removeExtraS(values[i]);
			}
			fillVector(conf.index, values, nameBlock);
			break;
		case METHOD:
			if (values.size() >  3)
				throw runtime_error("Wrong values number");
			methodsDirective(values, conf.methods);
			break;
		case SHOWDIR:
			checkPermission(values, conf.showDir);
			break;
		case UPLOAD:
			checkPermission(values, conf.upload);
			break;
		case UPLOADDIR:
			if (values.size() !=  1)
				throw runtime_error("Wrong values number");
			if (values[0][0] != '/')
				throw runtime_error("No / prefix");
			conf.uploadDir = removeExtraS(values[0]);
			break;
		case CGI:
			if (values.size() !=  2)
				throw runtime_error("Wrong values number");
			if (nameBlock != "server")
				conf.cgi.clear();
			if (values[0][0] != '.' || std::count(values[0].begin(), values[0].end(), '.') != 1)
				throw runtime_error("Invalid Extention");
			checkSimilarity(values[0], conf.cgi);
			conf.cgi[values[0]] = values[1];
			break;
		case CMBODYSIZE:
			if (values.size() !=  1)
				throw runtime_error("Wrong values number");
			convertToBytes(values[0], conf.max_body_size);
			break;
		case ERRORPAGE:
			errorPageDirective(values, conf.errorPage, nameBlock);
			break;
		case RETURN:
			directiveReturn(values, conf.status, conf.URL);
			break;
		case DELETE_STATIC:
			checkPermission(values, conf.deleteStatic);
			break;
		case AUTH:
			if (values.size() < 2)
				throw runtime_error("must be great than one value");
			fillVector(conf.auth, values, nameBlock);
			break;
		case KEY_WORD:
			fillVector(conf.keyWord, values, nameBlock);
			break;
		case TODELETE_SESSION:
			if (values.size() != 1)
				throw runtime_error("Wrong values number");
			conf.toDelete_session = values[0];
			break;
	}
}

static void	checkNames(Config& conf, string& name, int& num, string& nameBlock)
{
	size_t			i = 0;
	vector<string>	keys;

	if (conf.shouldReturn)
		throw runtime_error("There should be nothing after return");
	if (nameBlock != "server" && name == "listen")
		throw runtime_error("Invalid directive in " + nameBlock + " block");
	if (conf.arr.find(name) == conf.arr.end())
		throw runtime_error("Invalid directive in " + nameBlock + " block");
	keys = conf.arr.getKeys();
	while (i < keys.size())
	{
		if(keys[i] == name)
		{
			long&	a = conf.arr.at(name).toLong();
			if (!a)
			{
				num = i;
				a++;
			}
			else if (a == -1)
				num = i;
			else
				throw runtime_error(name + ": SPAM");
			return ;
		}
		i++;
	}
}

static void	initialArrDirective(json& arr)
{
	arr["listen"] = -1;
	arr["cgi"] = -1;
	arr["error_page"] = -1;
	arr["method"] = 0;
	arr["showdir"] = 0;
	arr["upload"] = 0;
	arr["uploaddir"] = 0;
	arr["root"] = 0;
	arr["client_max_body_size"] = 0;
	arr["index"] = 0;
	arr["return"] = 0;
	arr["delete_static_file"] = 0;
	arr["auth"] = 0;
	arr["keyword"] = 0;
	arr["toDelete_session"] = 0;
}

void	Config::fillDirective(size_t start, size_t end, string& configFile, string nameBlock, vector<Block>& servers)
{
	string	directive;
	int		f;

	initialArrDirective(this->arr);
	while (isspace(configFile[start]))
		start++;
	while (start < end)
	{
		vector<string>	values;
		string			name;
		int				num = -1;

		while (isspace(configFile[start]))
			start++;
		if (start >= end)
			break;
		f = configFile.find('\n', start);
		directive = configFile.substr(start, f - start);
		splitStr(directive, values);
		name = values[0];
		if ((name == "location" && nameBlock == name) || (name == "host" && nameBlock != "server"))
			throw runtime_error("Can not be " + name + " inside " + nameBlock);
		else if (name == "location")
		{
			Block	locationBlock;

			locationBlock.conf = *this;
			locationBlock.parseBlock(configFile, start, values, servers);
			locations.push_back(locationBlock);
			continue;
		}
		else if (name == "host")
		{
			Block	hostBlock;

			hostBlock.conf.IP = this->IP;
			hostBlock.conf.PORT = this->PORT;
			hostBlock.parseBlock(configFile, start, values, servers);
			servers.push_back(hostBlock);
			continue;
		}
		checkNames(*this, name, num, nameBlock);
		values.erase(values.begin());
		if (values.size() == 0)
			throw runtime_error("Value of [" + name + "] is empty");
		applyDirective(num, *this, values, nameBlock);
		start += f - start;
	}
}

Config::Config()
{
	root = ".";
	methods = 1;
	max_body_size = 1048576;
	showDir = false;
	upload = false;
	deleteStatic = false;
	status = 200;
	toDelete_session = "delete.d";
}

Config::~Config() {}
