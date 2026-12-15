#include "multiplexing.hpp"

void	getIpPort(sockaddr_in &info, json &data){
	unsigned char	*buff;
	string	string;
	
	buff = reinterpret_cast<unsigned char *>(&info.sin_addr.s_addr);
	string = to_string((long)buff[0]) + '.';
	string += to_string((long)buff[1]) + '.';
	string += to_string((long)buff[2]) + '.';
	string += to_string((long)buff[3]);
	data["ip"] = string;
	data["port"] = to_string((long)ntohs(info.sin_port)); 
}

EventManager::EventManager(): _special_event(0), _current_queue(0), _running(false) {}

EventManager::~EventManager(){
	for (size_t i = 0; i < _fds.size(); i++)
	{
		if (_fds[i].fd >= 0)
		{
			close(_fds[i].fd);
			reset_data(i);
		}
	}
}

void	EventManager::check(){
	int	p;
	int timeout = MAXTIME * 1000;

	if (_special_event)
		timeout = 10;
	p = poll(_fds.data(), _fds.size(), timeout);
	if (p < 0)
		throw std::runtime_error(strerror(errno));
}

int	createSocket(int ip, int port, json &data){
	int			sock;
	sockaddr_in	sockdata;
	int			opt = 1;

	sock = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0);
	if (sock == -1)
		return (-1);
	if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    	return (close(sock), -1);
	sockdata.sin_family = AF_INET;
	sockdata.sin_addr.s_addr = ip;
	sockdata.sin_port = port;
	if (bind(sock, (sockaddr *)&sockdata, sizeof(sockdata)) == -1)
		return (close(sock), -1);
	if (listen(sock, MAXPOLLFD) == -1)
		return (close(sock), -1);
	data["fd"] = sock;
	getIpPort(sockdata, data);
	return (sock);
}

void	EventManager::setupServer(){
	vector<int>	&ips = _config.servers.back().conf.IP;
	vector<int>	&ports = _config.servers.back().conf.PORT;
	vector<int> fds;
	vector<json> data;
	int fd;
	json	tmp;
	for (size_t i = 0; i < ips.size(); i++)
	{
		fd = createSocket(ips[i], ports[i], tmp);
		if (fd == -1)
		{
			for (size_t j = 0; j < fds.size(); j++)
				close(fds[j]);
			throw std::runtime_error(string("server setup: ") + strerror(errno));
		}
		fds.push_back(fd);
		data.push_back(tmp);
		tmp.clear();
	}
	for (size_t i = 0; i < data.size(); i++)
		createEvent(SOCKET, data[i]);
}

void	EventManager::startServer()
{
	_running = true;
	while (_running)
	{
		swapQueue();
		check();
		runEvents();
	}
}

void	EventManager::stop(){ _running = false; }

void	EventManager::addSpEvent(){ _special_event++; }

void	EventManager::removeSpEvent(){ _special_event--; }

void	EventManager::swapQueue(){ _current_queue = (_current_queue + 1) % 2; }

void	EventManager::addToFreeQueue(const Event &ev) { _queue[(_current_queue + 1) % 2].push_back(ev); }

json	EventManager::getData(size_t index){ return (_metadata[index].at("data").toJson()); }

void	EventManager::runEvents(){
	vector<Event>	&queue = _queue[_current_queue];

	if (queue.empty())
		throw std::runtime_error("no events");
	for(size_t i = 0; i < queue.size(); i++)
	{
		Event	&ev = queue[i];
		if (ev.timedout())
		{
			
			ev.mark();
			ev.remove();
			continue;
		}
		ev.execute();
	}
	queue.clear();
}

storage	EventManager::isfree(){
	if (!_free_space.empty())
		return (REPLACE);
	else if (_fds.size() < MAXPOLLFD)
		return (NEW);
	return (FULL);
}

size_t	EventManager::addNewFd(pollfd pfd, json metadata, storage store){
	size_t	i;
	removeSpEvent();
	if (store == REPLACE)
	{
		i = _free_space.front();
		_free_space.erase(_free_space.begin());
		_fds[i] = pfd;
		_metadata[i] = metadata;
	}
	else
	{
		i = _fds.size();
		_fds.push_back(pfd);
		_metadata.push_back(metadata);
	}
	return (i);
}

void	EventManager::createEvent(iotype type, json input){
	addSpEvent();
	input["type"] = type;
	addToFreeQueue(Event(this, -1, ADDFD, type, input));
}

void	EventManager::createLinkEvent(size_t index, json input){
	addToFreeQueue(Event(this, index, SENDRESPONSE, CLIENT, input));
}

void	EventManager::reset_data(size_t index)
{
	vector<JsonValue>	&fds = _metadata[index].at("files").toVector();
	vector<JsonValue>	&fnames = _metadata[index].at("file_names").toVector();

	for (size_t i = 0; i < fds.size(); i++) close(fds[i].toLong());
	fds.clear();
	clean_pid(index, NULL);
	clean_dir(index);
	for (size_t i = 0; i < fnames.size(); i++) std::remove(fnames[i].toString().c_str());
	fnames.clear();
}

void	EventManager::mark(size_t index){
	_metadata[index].at("expired").toBool() = true;
}

void	EventManager::removeFd(size_t index){
	json	&data = _metadata[index].at("data").toJson();
	bool	&expired = _metadata[index].at("expired").toBool();
	removeSpEvent();
	close(_fds[index].fd);
	_fds[index].fd = -1;
	reset_data(index);
	if (expired && data.find("index") != data.end())
	{
		unsigned long	&i = data.at("index").toULong();
		if (data.find("ok") != data.end())
		{
			bool			&ok = data.at("ok").toBool();
			ok = false;
		}
		data.at("Object").toJson().at("status_code") = 500;
		data.at("Object").toJson().at("emptyLine") = "\r\n";
		data.at("Object").toJson().at("timeOut") = true;
		_fds[i].events = POLLOUT;
		addToFreeQueue(Event(this, i, SENDRESPONSE, CLIENT, data));
	}
	data.clear();
	_free_space.push_back(index);
}

int	EventManager::getRevent(size_t index){
	return (_fds[index].revents);
}

int	EventManager::getFd(size_t index){
	return (_fds[index].fd);
}

WebServer	&EventManager::getConfig(){
	return (_config);
}

Block	&EventManager::getHost(size_t index){
	return (_config.servers[index]);
}

map<string, json>	&EventManager::getSessions(){
	return (_sessions);
}

void	EventManager::setPollEvent(size_t index, int event){
	_fds[index].events = event;
}

json	EventManager::toJson(){
	json	ar;
	ar["fd_data"] = vector<JsonValue>();
	vector<JsonValue>	*arr = &ar.at("fd_data").toVector();
	for (size_t i = 0; i < _fds.size(); i++)
	{
		json	j;
		j["fd"] = _fds[i].fd;
		j["event"] = _fds[i].events;
		j["revent"] = _fds[i].revents;
		j["metadata"] = _metadata[i];
		arr->push_back(j);
	}
	ar["queue1"] = vector<JsonValue>();
	arr = &(ar.at("queue1").toVector());
	for (size_t i = 0; i < _queue[0].size(); i++)
		arr->push_back(_queue[0][i].toJson());
	ar["queue2"] = vector<JsonValue>();
	arr = &(ar.at("queue2").toVector());
	for (size_t i = 0; i < _queue[1].size(); i++)
		arr->push_back(_queue[1][i].toJson());
	ar["free_space"] = vector<JsonValue>();
	arr = &(ar.at("free_space").toVector());
	for (size_t i = 0; i < _free_space.size(); i++)
		arr->push_back(JsonValue(_free_space[i]));
	return (ar);
}

void	EventManager::add_fd(size_t index, int fd){
	vector<JsonValue> &fds = _metadata[index].at("files").toVector();
	fds.push_back(JsonValue(fd));
}

DIR	*EventManager::getDir(size_t index)
{
	long	&dirIndex = _metadata[index].at("dir").toLong();

	if(dirIndex == -1)
		return (NULL);
	return (_opend_dirs[dirIndex]);
}

void	EventManager::add_dir(size_t index, DIR *dir){
	long	&dirIndex = _metadata[index].at("dir").toLong();
	for (size_t i = 0; i < _opend_dirs.size(); i++)
	{
		if (!_opend_dirs[i])
		{
			dirIndex = i;
			_opend_dirs[i] = dir;
			return ;
		}
	}
	dirIndex = _opend_dirs.size();
	_opend_dirs.push_back(dir);
}

void	EventManager::add_pid(size_t index, pid_t pid){
	long	&p = _metadata[index].at("processes").toLong();
	p = pid;
}

void	EventManager::add_fname(size_t index, const string& path){
	vector <JsonValue> &fnames = _metadata[index].at("file_names").toVector();
	if (std::find(fnames.begin(), fnames.end(), path) != fnames.end())
		return ;
	fnames.push_back(JsonValue(path));
}

void	EventManager::pop(size_t index, int fd){
	vector<JsonValue> &fds = _metadata[index].at("files").toVector();
	vector<JsonValue>::iterator  pos = std::find(fds.begin(), fds.end(), JsonValue(fd));

	fds.erase(pos);
}

void	EventManager::clean_fd(size_t index, int fd){
	vector<JsonValue> &fds = _metadata[index].at("files").toVector();
	vector<JsonValue>::iterator  pos = std::find(fds.begin(), fds.end(), JsonValue(fd));
	close(pos->toLong());
	fds.erase(pos);
}

void	EventManager::clean_dir(size_t index){
	long	&dirIndex = _metadata[index].at("dir").toLong();
	if (dirIndex == -1)
		return ;
	closedir(_opend_dirs[dirIndex]);
	_opend_dirs[dirIndex] = NULL;
	dirIndex = -1;
}

void	EventManager::clean_pid(size_t index, int *wait_data)
{
	long	&pid = _metadata[index].at("processes").toLong();
	if (pid == -1)
		return ;
	kill(pid, SIGKILL);
	waitpid(pid, wait_data, 0);
	pid = -1;
}

int	EventManager::clean_fname(size_t index, const string &path)
{
	vector<JsonValue> &fds = _metadata[index].at("file_names").toVector();
	vector<JsonValue>::iterator  pos = std::find(fds.begin(), fds.end(), JsonValue(path));
	int rtn = std::remove(path.c_str());
	if (pos != fds.end())
		fds.erase(pos);
	return (rtn);
}

bool	EventManager::isOk(size_t index){
	return (_metadata[index].at("ok").toBool());
}

void	EventManager::shutDownPipes(size_t index){
	json	&mdata = _metadata[index];
	if (mdata.find("ok") == mdata.end())
		return ;
	bool	&ok = mdata.at("ok").toBool();

	ok = false;
}

void	EventManager::setCGIEventCounter(size_t index){
	json	&mdata = _metadata[index];

	mdata["events"] = 2;
	mdata["ok"] = true;
}

void	EventManager::removeCGIEvent(size_t index){
	json	&mdata = _metadata[index];
	long	&counter = mdata.at("events").toLong();

	counter--;
	if (!counter)
	{
		mdata.erase("events");
		mdata.erase("ok");
	}
}
