#include "Json.hpp"

json::json(){}

json::json(const json &j):_data(j._data){}

json::json(const map<string, JsonValue> &data) : _data(data){}

json::json(const pair<string, JsonValue> &node){
	_data.insert(node);
}

bool	json::empty(){ return (_data.empty()); }

static string	replacews(string &str) {
	string	arr[] = {"\\t", "\\n", "\\v", "\\f", "\\r"};
	string	s;
	for (size_t i = 0;i < str.size(); i++)
	{
		switch (str[i])
		{
			case '\t': s += "\\t" ;break;
			case '\n': s += "\\n" ;break;
			case '\v': s += "\\v" ;break;
			case '\f': s += "\\f" ;break;
			case '\r': s += "\\r" ;break;
			case '"': s += "\\\"" ;break;
			case '\\': s += "\\\\" ;break;
			default: s += str[i] ;break;
		}
	}
	return (s);
}

string	json::toString() const
{
	std::string	value = "{";
	for (const_iterator it = begin(); it != end(); it++)
	{
		const_iterator	next = it;
		string	str = it->second.toPrintable();
		if (it->second.isString())
			str = string("\"") + replacews(str) + "\"";
		std::advance(next, 1);
		value += "\"" + it->first + "\": " + str;
		if (next != end())
			value += ", ";
	}
	
	value += "}";
	return (value);
}


json::iterator	json::begin(){
	return (_data.begin());
}

json::const_iterator	json::begin() const{
	return (_data.begin());
}

json::iterator	json::end(){
	return (_data.end());
}

json::const_iterator	json::end() const{
	return (_data.end());
}

void	json::erase(const string &key){
	_data.erase(key);
}

void	json::clear(){
	_data.clear();
}

json::iterator	json::find(const string &key){
	return (_data.find(key));
}

json::const_iterator	json::find(const string &key) const{
	return (_data.find(key));
}

JsonValue	&json::at(const string &key){
	iterator	it = find(key);
	if (it == end())
		throw std::out_of_range(key + ": key out of range");
	return (it->second);
}

vector<string>	json::getKeys() const{
	vector<string>	keys;
	for (const_iterator it = begin(); it != end(); it++)
		keys.push_back(it->first);
	return (keys);
}

json	&json::operator=(const json &j)
{
	if (this != &j)
		_data = j._data;
	return (*this);
}

JsonValue	&json::operator[](const string &key)
{
	return (_data[key]);
}

bool	json::operator==(const json& j) const{
	return (_data == j._data);
}

ostream	&operator<<(ostream &out, const json &j)
{
	out << j.toString();
	return (out);
}

json::~json(){}
