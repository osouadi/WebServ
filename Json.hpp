#ifndef __JSON_HPP__
#define __JSON_HPP__

#include "JsonValue.hpp"

class json
{
	private:
		map<string, JsonValue>	_data;
	public:
		typedef map<string, JsonValue>::const_iterator const_iterator;
		typedef map<string, JsonValue>::iterator iterator;
		json();
		json(const json &j);
		json(const map<string, JsonValue> &data);
		json(const pair<string, JsonValue> &node);
		~json();
		JsonValue		&operator[](const string &key);
		json			&operator=(const json &j);
		bool			operator==(const json &j) const;
		bool			empty();
		string			toString() const;
		iterator		begin();
		const_iterator	begin() const;
		iterator		end();
		const_iterator	end() const;
		JsonValue		&at(const string &key);
		vector<string>	getKeys() const;
		void			clear();
		void			erase(const string &key);
		iterator		find(const string &key);
		const_iterator	find(const string &key) const;
		friend ostream	&operator<<(ostream &out,const json &t);
};

#endif