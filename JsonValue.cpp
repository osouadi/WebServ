#include "Json.hpp"
#include "JsonValue.hpp"

//!---------------EXEPTIONS---------------!

JsonValue::BadCastExeption::BadCastExeption(enum _type a, enum _type b)
{
	string	errors[] = {"NULL", "BOOL", "LONG", "ULONG", "STRING", "JSON", "VECTOR"};
	_message = std::string("BadCastExeption: trying to cast ") + errors[a] + " to " + errors[b];
}

JsonValue::BadCastExeption::~BadCastExeption() throw(){}

const char	*JsonValue::BadCastExeption::what() const throw()
{
	return (_message.c_str());
}

//!---------------STATIC_HELPERS---------------!

string	to_string(bool value)
{
	if (value)
		return ("true");
	return ("false");
}

string	to_string(long value)
{
	string	val;
	bool sign = value < 0;
	if (value == 0)
		return "0";
	if (value == LONG_MIN)
		return ("-9223372036854775808");
	if (sign)
		value = -value;
	while (value != 0)
	{
		val.insert(0, 1, value % 10 + 48);
		value /= 10;
	}
	if (sign)
		val.insert(0, 1, '-');
	return (val);
}

string	to_string(unsigned long value)
{
	string	val;
	if (value == 0)
		return "0";
	while (value != 0)
	{
		val.insert(0, 1, value % 10 + 48);
		value /= 10;
	}
	return (val);
}

static string	to_string(const vector<JsonValue> &value)
{
	string	val = "[";
	for (size_t i = 0; i < value.size(); i++)
	{
		string	str = value[i].toPrintable();
		if (value[i].isString())
			str = string("\"") + str + "\"";
		val += str;

		if (i + 1 != value.size())
			val += ", ";
	}
	val += "]";
	return (val);
}

//!---------------HELPERS---------------!

void	JsonValue::destroyResources()
{
	switch (_t)
	{
		case STRING:
			(reinterpret_cast<string *>(_buffer))->~basic_string();
			break;

		case JSON:
			(reinterpret_cast<json *>(_buffer))->~json();
			break;
		
		case VECTOR:
			(reinterpret_cast<vector<JsonValue> *>(_buffer))->~vector();
			break;
		
		default:
			break;
	}
}

void	JsonValue::setupData(const long long data[DATA_BUFFER_SIZE])
{
	switch (_t)
	{
		case STRING:
			new (_buffer) string(*reinterpret_cast<const string *>(data));
			break;

		case JSON:
			new (_buffer) json(*reinterpret_cast<const json *>(data));
			break;

		case VECTOR:
			new (_buffer) vector<JsonValue>(*reinterpret_cast<const vector<JsonValue> *>(data));
			break;

		
		default:
			std::memcpy(_buffer, data, DATA_BUFFER_SIZE);
			break;
	}
}

string	JsonValue::toPrintable() const{
	switch (_t)
	{
		case NONE:
			return "null";
		
		case BOOL:
			return (to_string(*reinterpret_cast<const bool *>(_buffer)));

		case STRING:
			return (*reinterpret_cast<const string *>(_buffer));

		case ULONG:
			return (to_string(*reinterpret_cast<const unsigned long *>(_buffer)));

		case JSON:
				return (*reinterpret_cast<const json *>(_buffer)).toString();

		case VECTOR:
			return (to_string(*reinterpret_cast<const vector<JsonValue> *>(_buffer)));

		default:
			return (to_string(*reinterpret_cast<const long *>(_buffer)));
			break;
	}
}

//!---------------CONSTRUCTORS---------------!

JsonValue::JsonValue() : _t(NONE){
	*reinterpret_cast<long *>(_buffer) = 0;
}

JsonValue::JsonValue(const JsonValue &j) : _t(j._t){
	setupData(j._buffer);
}

JsonValue::JsonValue(const bool &val) : _t(BOOL){
	*reinterpret_cast<bool *>(_buffer) = val;
}

JsonValue::JsonValue(const char *val) : _t(STRING){
	new (_buffer) string(val);
}

JsonValue::JsonValue(const int &val) : _t(LONG){
	*reinterpret_cast<long *>(_buffer) = val;
}

JsonValue::JsonValue(const long &val) : _t(LONG){
	*reinterpret_cast<long *>(_buffer) = val;
}

JsonValue::JsonValue(const unsigned int &val) : _t(ULONG){
	*reinterpret_cast<unsigned long *>(_buffer) = val;
}

JsonValue::JsonValue(const unsigned long &val) : _t(ULONG){
	*reinterpret_cast<unsigned long *>(_buffer) = val;
}

JsonValue::JsonValue(const string &val) : _t(STRING){
	new (_buffer) string(val);
}

JsonValue::JsonValue(const json &val) : _t(JSON){
	new (_buffer) json(val);
}

JsonValue::JsonValue(const vector<JsonValue> &val) : _t(VECTOR){
	new (_buffer) vector<JsonValue>(val);
}

//!---------------OPERATORS---------------!

JsonValue	&JsonValue::operator=(const JsonValue &t)
{
	if (this != &t)
	{
		destroyResources();
		_t = t._t;
		setupData(t._buffer);
	}
	return (*this);
}

JsonValue	&JsonValue::operator=(const bool &val)
{
	destroyResources();
	_t = BOOL;
	*reinterpret_cast<bool *>(_buffer) = val;
	return (*this);
}

JsonValue	&JsonValue::operator=(const char *val)
{
	destroyResources();
	_t = STRING;
	new (_buffer) string(val);
	return (*this);
}

JsonValue	&JsonValue::operator=(const int	&val)
{
	destroyResources();
	_t = LONG;
	*reinterpret_cast<long *>(_buffer) = val;
	return (*this);
}

JsonValue	&JsonValue::operator=(const long	&val)
{
	destroyResources();
	_t = LONG;
	*reinterpret_cast<long *>(_buffer) = val;
	return (*this);
}

JsonValue	&JsonValue::operator=(const unsigned int &val)
{
	destroyResources();
	_t = ULONG;
	*reinterpret_cast<unsigned long *>(_buffer) = val;
	return (*this);
}

JsonValue	&JsonValue::operator=(const unsigned long &val)
{
	destroyResources();
	_t = ULONG;
	*reinterpret_cast<unsigned long *>(_buffer) = val;
	return (*this);
}

JsonValue	&JsonValue::operator=(const string &val)
{
	destroyResources();
	_t = STRING;
	new (_buffer) string(val);
	return (*this);
}

JsonValue	&JsonValue::operator=(const json &val)
{
	destroyResources();
	_t = JSON;
	new (_buffer) json(val);
	return (*this);
}

JsonValue	&JsonValue::operator=(const vector<JsonValue> &val)
{
	destroyResources();
	_t = VECTOR;
	new (_buffer) vector<JsonValue>(val);
	return (*this);
}


ostream	&operator<<(ostream &out,const JsonValue &t)
{
	out << t.toPrintable();
	return (out);
}

//!---------------SAFE_CONVERSION---------------!

bool	&JsonValue::toBool(){
	if (_t != BOOL)
		throw BadCastExeption(_t, BOOL);
	return (*reinterpret_cast< bool *>(_buffer));
}

long	&JsonValue::toLong(){
	if (_t != LONG)
		throw BadCastExeption(_t, LONG);
	return (*reinterpret_cast< long *>(_buffer));
}

unsigned long	&JsonValue::toULong(){
	if (_t != ULONG)
		throw BadCastExeption(_t, ULONG);
	return (*reinterpret_cast< unsigned long *>(_buffer));
}

string	&JsonValue::toString(){
	if (_t != STRING)
		throw BadCastExeption(_t, STRING);
	return (*reinterpret_cast< string *>(_buffer));
}

json	&JsonValue::toJson(){
	if (_t != JSON)
		throw BadCastExeption(_t, JSON);
	return (*reinterpret_cast< json *>(_buffer));
}

vector<JsonValue>	&JsonValue::toVector(){
	if (_t != VECTOR)
		throw BadCastExeption(_t, VECTOR);
	return (*reinterpret_cast<vector<JsonValue> *>(_buffer));
}

const bool	&JsonValue::toBool() const{
	if (_t != BOOL)
		throw BadCastExeption(_t, BOOL);
	return (*reinterpret_cast<const bool *>(_buffer));
}

const long	&JsonValue::toLong() const{
	if (_t != LONG)
		throw BadCastExeption(_t, LONG);
	return (*reinterpret_cast<const long *>(_buffer));
}

const unsigned long	&JsonValue::toULong() const{
	if (_t != ULONG)
		throw BadCastExeption(_t, ULONG);
	return (*reinterpret_cast<const unsigned long *>(_buffer));
}

const string	&JsonValue::toString() const{
	if (_t != STRING)
		throw BadCastExeption(_t, STRING);
	return (*reinterpret_cast<const string *>(_buffer));
}

const json	&JsonValue::toJson() const{
	if (_t != JSON)
		throw BadCastExeption(_t, JSON);
	return (*reinterpret_cast<const json *>(_buffer));
}

const vector<JsonValue>	&JsonValue::toVector() const{
	if (_t != VECTOR)
		throw BadCastExeption(_t, VECTOR);
	return (*reinterpret_cast<const vector<JsonValue> *>(_buffer));
}

bool	JsonValue::operator==(const JsonValue& val) const{
	if (_t != val._t)
		return (false);
	switch (_t)
	{
		case NONE:
			return (true);
		case BOOL:
			return (toBool() == val.toBool());
		case LONG:
			return (toLong() == val.toLong());
		case ULONG:
			return (toULong() == val.toULong());
		case STRING:
			return (toString() == val.toString());
		case JSON:
			return (toJson() == val.toJson());
		default:
			return (toVector() == val.toVector());
	}
}

//!---------------Boolean---------------!

bool	JsonValue::isNull() const{
	return (_t == NONE);
}

bool	JsonValue::isBool() const{
	return (_t == BOOL);
}

bool	JsonValue::isLong() const{
	return (_t == LONG);
}

bool	JsonValue::isULong() const{
	return (_t == ULONG);
}

bool	JsonValue::isString() const{
	return (_t == STRING);
}

bool	JsonValue::isJson() const{
	return (_t == JSON);
}

bool	JsonValue::isVector() const{
	return (_t == VECTOR);
}

//!---------------DESTRUCTOR---------------!

JsonValue::~JsonValue(){
	destroyResources();
}