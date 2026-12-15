#include "multiplexing.hpp"

static events	chooseEvent(iotype type)
{
	events	t[] = {PIPEREAD, PIPEWRITE, READREQUEST, ACCEPTCLIENT};
	return (t[type]);
}

static iotype	chooseIoType(events type)
{
	switch (type)
	{
		case ACCEPTCLIENT:
			return (SOCKET);
		case READREQUEST:
			return (CLIENT);
		case PIPEWRITE:
			return (PIPEOUT);
		case PIPEREAD:
			return (PIPEIN);
		default:
			return (CLIENT);
	}
}

EventManager::Event::Event(EventManager *manager, size_t index, events type, iotype fdtype, json input) : _manager(manager), _born(std::time(NULL)), _index(index), _event(type), _type(fdtype), _input(input){
	void	(Event::*callBacks[])(json&) = {&Event::addFd, &Event::acceptClient, &Event::readRequest, &Event::sendResponse, &Event::pipeRead, &Event::pipeWrite, &Event::removeFd};
	_callBack = callBacks[type];
}

EventManager::Event::Event(const Event &event) : _manager(event._manager), _born(event._born), _index(event._index), _event(event._event), _type(event._type), _input(event._input), _callBack(event._callBack){}

EventManager::Event::~Event(){}

EventManager::Event	&EventManager::Event::operator=(const Event &event) {
	_manager = event._manager;
	_born = event._born;
	_index = event._index;
	_event = event._event;
	_type = event._type;
	_input = event._input;
	_callBack = event._callBack;
	return (*this);
}

string	EventManager::Event::getEventTypeString() const{
	string	types[] = {"PIPEIN", "PIPEOUT", "CLIENT", "SOCKET"};
	return (types[_type]);
}

string	EventManager::Event::getEventString() const{
	string	events[] = {"ADDFD", "ACCEPTCLIENT", "READREQUEST", "SENDRESPONSE", "PIPEREAD", "PIPEWRITE","REMOVEFD"};
	return (events[_event]);
}

json	EventManager::Event::toJson() const{
	json	j;
	tm		*time = localtime(&_born);
	char	buff[20];
	strftime(buff, 20, "%y/%m/%d %H-%M-%S", time);
	j["born"] = buff;
	j["index"] = _index;
	j["event"] = getEventString();
	j["type"] = getEventTypeString();
	j["input"] = _input;
	return (j);
}

void	EventManager::Event::postpone(){
	_manager->addToFreeQueue(Event(*this));
}

void	EventManager::Event::requeue(){
	_manager->addToFreeQueue(Event(_manager, _index, _event, _type, _input));
}

void	EventManager::Event::execute(){ 
	(this->*_callBack)(_input);
}

void	EventManager::Event::remove(){
	_manager->addSpEvent();
	_manager->addToFreeQueue(Event(_manager, _index, REMOVEFD, _type, json()));
}

void	EventManager::Event::nextEvent(events ev, json input){
	_manager->addToFreeQueue(Event(_manager, _index, ev, chooseIoType(ev), input));
}

void	EventManager::Event::createLinkEvent(size_t index, json input){
	_manager->setPollEvent(index, POLLOUT);
	_manager->createLinkEvent(index, input);
}

int	EventManager::Event::getRevent(){
	return (_manager->getRevent(_index));
}

size_t	EventManager::Event::getIndex(){
	return (_index);
}

int	EventManager::Event::getFd(){
	return (_manager->getFd(_index));
}

json	EventManager::Event::getData(){ return (_manager->getData(_index)); }

WebServer	&EventManager::Event::getConfig(){
	return (_manager->getConfig());
}

Block	&EventManager::Event::getHost(size_t index){
	return (_manager->getHost(index));
}

map<string, json>	&EventManager::Event::getSessions(){
	return (_manager->getSessions());
}

void	EventManager::Event::setPollEvent(int event){
	_manager->setPollEvent(_index, event);
}

//*!--------------dataManagement--------------!//

int		EventManager::Event::open(const string& path, int flags, mode_t mode){
	size_t	index = _index;
	int	fd = ::open(path.c_str(), flags, mode);
	if (fd == -1)
		return (fd);
	if (_input.find("index") != _input.end())
		index = _input.at("index").toULong();
	_manager->add_fd(index, fd);
	return (fd);
}

int		EventManager::Event::create(const string& path, int flags, mode_t mode){
	size_t	index = _index;
	int	fd = open(path, flags, mode);
	if (fd == -1)
		return (fd);
	if (_input.find("index") != _input.end())
		index = _input.at("index").toULong();
	_manager->add_fname(index, path);
	return (fd);
}

DIR	*EventManager::Event::getdir(){
	return (_manager->getDir(_index));
}

DIR	*EventManager::Event::opendir(const string &dirname){
	DIR	*dir = ::opendir(dirname.c_str());
	if (!dir)
		return (NULL);
	_manager->add_dir(_index, dir);
	return (dir);
}

int		EventManager::Event::pipe(int fd[2]){
	size_t	index = _index;
	int result = ::pipe(fd);
	int flags;
	if (result == -1)
		return (result);
	flags = fcntl(fd[0], F_GETFL);
	if (flags == -1)
		return (close(fd[0]), close(fd[1]), flags);
	flags = fcntl(fd[0], F_SETFL, flags | O_NONBLOCK);
	if (flags == -1)
		return (close(fd[0]), close(fd[1]), flags);
	flags = fcntl(fd[1], F_GETFL);
	if (flags == -1)
		return (close(fd[0]), close(fd[1]), flags);
	flags = fcntl(fd[1], F_SETFL, flags | O_NONBLOCK);
	if (flags == -1)
		return (close(fd[0]), close(fd[1]), flags);
	if (_input.find("index") != _input.end())
		index = _input.at("index").toULong();
	_manager->add_fd(index, fd[0]);
	_manager->add_fd(index, fd[1]);
	return (result);
}

int		EventManager::Event::fork(){
	size_t	index = _index;
	pid_t	pid;
	if (_input.find("index") != _input.end())
		index = _input.at("index").toULong();
	pid = ::fork();
	if (pid == -1)
		return (pid);
	if (pid)
		_manager->add_pid(index, pid);
	return (pid);
}

void	EventManager::Event::pop(int fd){
	size_t	index = _index;
	if (_input.find("index") != _input.end())
		index = _input.at("index").toULong();
	_manager->pop(index, fd);
}

void	EventManager::Event::close(int fd){
	size_t	index = _index;
	if (_input.find("index") != _input.end())
		index = _input.at("index").toULong();
	if (fd == -1)
		return ;
	_manager->clean_fd(index, fd);
}

int	EventManager::Event::unlink(const string& path){
	size_t	index = _index;
	if (_input.find("index") != _input.end())
		index = _input.at("index").toULong();
	return (_manager->clean_fname(index, path));
}

void	EventManager::Event::wait(int *wait_data){
	size_t	index = _index;
	if (_input.find("index") != _input.end())
		index = _input.at("index").toULong();
	_manager->clean_pid(index, wait_data);
}

void	EventManager::Event::closedir(){
	_manager->clean_dir(_index);
}

void	EventManager::Event::reset(){
	_manager->reset_data(_index);
}

//*!--------------eventsHelpers--------------!//

bool	EventManager::Event::timedout()
{
	if (_event == ADDFD || _event == ACCEPTCLIENT || _event == REMOVEFD || _manager->getRevent(_index))
		return (false);
	return (std::time(NULL) - _born > MAXTIME);
}

void	EventManager::Event::mark(){
	_manager->mark(_index);
}

void	EventManager::Event::removeFd(json &input){
	(void)input;
	_manager->removeFd(_index);
}

void	EventManager::Event::addFd(json &input){
	storage	s = _manager->isfree();
	pollfd	pfd;
	json	mt;
	size_t	index;
	events	event;

	if (s == FULL)
		return (requeue());
	pfd.fd = input.at("fd").toLong();
	pfd.events = POLLIN;
	if (_type == PIPEIN)
		pfd.events = POLLOUT;
	pfd.revents = 0;
	input.erase("fd");
	mt["expired"] = false;
	if (!input.empty())
		mt["data"] = input;
	mt["files"] = vector<JsonValue>();
	mt["dir"] = -1;
	mt["processes"] = -1;
	mt["file_names"] = vector<JsonValue>();
	index = _manager->addNewFd(pfd, mt, s);
	event = chooseEvent(_type);
	_manager->addToFreeQueue(Event(_manager, index, event, chooseIoType(event), json()));
}

void	EventManager::Event::addEvent(iotype type, json input){
	_manager->createEvent(type, input);
}

void	EventManager::Event::acceptClient(json &input){
	(void)input;
	int			pevent = getRevent();
	int			fd;
	sockaddr_in	addr;
	socklen_t	len;
	json		data;
	if (pevent & (POLLERR | POLLHUP))
		return (remove());
	if (_manager->isfree() == FULL)
		return (requeue());
	if (!(pevent & POLLIN))
		return (requeue());
	len = sizeof(addr);
	std::memset(&addr, 0, sizeof(addr));
	fd = accept(getFd(), reinterpret_cast<sockaddr *>(&addr), &len);
	if (fd == -1)
		return (requeue());
	data["fd"] = fd;
	data["parent"] = _index;
	getIpPort(addr, data);
	_manager->createEvent(CLIENT, data);
	requeue();
}

bool	EventManager::Event::isOk(size_t index){
	return (_manager->isOk(index));
}

void	EventManager::Event::shutDownPipes(size_t index){
	_manager->shutDownPipes(index);
}

void	EventManager::Event::setCGIEventCounter(){
	setPollEvent(0);
	_manager->setCGIEventCounter(_index);
}

void	EventManager::Event::removeCGIEvent(size_t index){
	_manager->removeCGIEvent(index);
}
