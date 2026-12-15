#ifndef __JSONVALUE_HPP__
#define __JSONVALUE_HPP__

#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <exception>
#include <algorithm>
#include <cstring>
#include <sstream>
#include <cmath>
#include <limits.h>

using	std::string;
using	std::map;
using	std::pair;
using	std::vector;
using	std::ostream;
using	std::exception;

class	json;

#define DATA_BUFFER_SIZE 8

enum _type
{
	NONE,
	BOOL,
	LONG,
	ULONG,
	STRING,
	JSON,
	VECTOR
};

class JsonValue
{
	private:
		
		
		class BadCastExeption : public exception
		{
			private:
				string _message;
			public:
				BadCastExeption(enum _type a, enum _type b);
				~BadCastExeption() throw();
				const char	*what(void) const throw();
		};
		
		enum _type	_t;
		long long	_buffer[8];
		void		destroyResources();
		void		setupData(const long long data[DATA_BUFFER_SIZE]);
	public:
		JsonValue();
		JsonValue(const JsonValue           &t);
		JsonValue(const bool              &val);
		JsonValue(const char              *val);
		JsonValue(const int               &val);
		JsonValue(const unsigned int      &val);
		JsonValue(const long              &val);
		JsonValue(const unsigned long     &val);
		JsonValue(const string            &val);
		JsonValue(const json              &val);
		JsonValue(const vector<JsonValue> &val);
		~JsonValue();
		JsonValue			&operator=(const JsonValue			&e);
		JsonValue			&operator=(const bool				&val);
		JsonValue			&operator=(const char				*val);
		JsonValue			&operator=(const int				&val);
		JsonValue			&operator=(const unsigned int		&val);
		JsonValue			&operator=(const long				&val);
		JsonValue			&operator=(const unsigned long		&val);
		JsonValue			&operator=(const string				&val);
		JsonValue			&operator=(const json				&val);
		JsonValue			&operator=(const vector<JsonValue>	&val);
		bool				operator==(const JsonValue			&val) const;
		string				toPrintable() const;
		bool				&toBool();
		long				&toLong();
		unsigned long		&toULong();
		string				&toString();
		json				&toJson();
		vector<JsonValue>	&toVector();
		const bool				&toBool() const;
		const long				&toLong() const;
		const unsigned long		&toULong() const;
		const string			&toString() const;
		const json				&toJson() const;
		const vector<JsonValue>	&toVector() const;
		bool	isNull() const;
		bool	isBool() const;
		bool	isLong() const;
		bool	isULong() const;
		bool	isString() const;
		bool	isJson() const;
		bool	isVector() const;
		friend ostream	&operator<<(ostream &out,const JsonValue &t);
};

string	to_string(bool value);
string	to_string(long value);
string	to_string(unsigned long value);


#endif