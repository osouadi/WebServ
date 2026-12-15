#ifndef __BLUE_PRINT_HPP__
#define __BLUE_PRINT_HPP__

#include <netinet/in.h>
#include <fcntl.h>
#include "Json.hpp"

using std::cout;
using std::endl;
using std::cerr;
using std::runtime_error;

typedef enum __method__{
	GET = 1,
	POST = 2,
	DELETE = 4
} method;

typedef enum __directive__{
	AUTH,
	CGI,
	CMBODYSIZE,
	DELETE_STATIC,
	ERRORPAGE,
	INDEX,
	KEY_WORD,
	LISTEN,
	METHOD,
	RETURN,
	ROOT,
	SHOWDIR,
	TODELETE_SESSION,
	UPLOAD,
	UPLOADDIR
} directive;

class Block;

class Config
{
	public:
		Config();
		~Config();
		json				arr;
		char				methods;
		string				root;
		size_t				max_body_size;
		vector<int>			IP;
		vector<int>			PORT;
		vector<string>		index;
		vector<string>		auth;
		vector<string>		keyWord;
		bool				deleteStatic;
		bool				showDir;
		bool				upload;
		string				uploadDir;
		map<string, string>	cgi;
		int					status;
		string				URL;
		map<int, string>	errorPage;
		string				toDelete_session;
		vector<Block>		locations;
		static int			shouldReturn;
		void	parseListen(string str);
		void	fillDirective(size_t start, size_t end, string& configFile, string nameBlock, vector<Block>& servers);
};

class Block
{
	public:
		Block();
		string	wayPoint;
		Config	conf;
		void	parseBlock(string& configFile, size_t& start, vector<string>& values, vector<Block>& servers);
};

class WebServer
{
	public:
		WebServer();
		vector<Block>	servers;
		void			parseConfigFile(string& configFile);
};

void	checkSimilarity(vector<int> v1, vector<int> v2);
void	checkSimilarity(vector<Block>& blocks, string& wayPoint);
void	checkSimilarity(vector<string> &values);
void	checkSimilarity(int& key, map<int, string>& m);
void	checkSimilarity(string& key, map<string, string>& m);
void	skipWhiteSpaces(string& str);
void	splitWithSep(string str, vector<string>& values, string seperator);
void	splitStr(string str, vector<string>& values);
bool	strIsPrint(string& str);
bool	strIsDigit(string& str);
bool	strIsSpace(string& str);
void	strToUpper(string& str);
void	strtoLower(string& str);
string	removeExtraS(std::string path);
void	convertToBytes(string str, size_t& size);
void	checkPermission(vector<string>& values, bool& var);
void	methodsDirective(vector<string> &values, char& methods);
void	fillVector(vector<string>& arr, vector<string>& values, string &nameBlock);
void	directiveReturn(vector<string>& values, int& status, string& URL);
void	errorPageDirective(vector<string>& values, map<int, std::string>& errorPage, string& nameBlock);

#endif