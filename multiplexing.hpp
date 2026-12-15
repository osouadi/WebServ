#ifndef __MULTIPLEXING_HPP__
#define __MULTIPLEXING_HPP__

#include <poll.h>
#include <arpa/inet.h>
#include <ctime>
#include <wait.h>
#include <dirent.h>
#include "blue_prints.hpp"


#define MAXPOLLFD 900
#define MAXTIME 30
#define MAXBUFF 8000
#define MAXLINE 102400	//!	100KB
#define	MAXHEADERS 1000
#ifndef TMP
# define TMP "/tmp/"
#endif

enum	events{
	ADDFD,
	ACCEPTCLIENT,
	READREQUEST,
	SENDRESPONSE,
	PIPEWRITE,
	PIPEREAD,
	REMOVEFD
};

enum	iotype{
	PIPEIN,
	PIPEOUT,
	CLIENT,
	SOCKET
};

enum	storage{
	FULL,
	NEW,
	REPLACE
};

class EventManager
{
	public:
		class	Event
		{
			public:
				EventManager	*_manager;
				time_t			_born;
				size_t			_index;
				events			_event;
				iotype			_type;
				json			_input;
				void			(Event::*_callBack)(json&);
				Event(EventManager *manager, size_t index, events type, iotype fdtype, json input);
				Event(const Event &event);
				~Event();
				Event	&operator=(const Event &event);
				void	removeFd(json &input);
				void	addFd(json &input);
				void	acceptClient(json &input);
				void	readRequest(json &input);
				void	sendResponse(json &input);
				void	pipeWrite(json &input);
				void	pipeRead(json &input);
				void	addEvent(iotype type, json input);
				void	postpone();
				void	requeue();
				void	nextEvent(events type, json input);
				bool	timedout();
				void	remove();
				void	mark();
				void	execute();
				WebServer			&getConfig();
				Block				&getHost(size_t index);
				map<string, json>	&getSessions();
				size_t	getIndex();
				void	createLinkEvent(size_t index, json input);
				json	getData();
				void	setPollEvent(int event);
				int		getFd();
				int		getRevent();
				json	toJson() const;
				string	getEventString() const;
				string	getEventTypeString() const;
				int		open(const string& path, int flags, mode_t mode);
				int		create(const string& path, int flags, mode_t mode);
				DIR		*getdir();
				DIR		*opendir(const string &dirname);
				int		pipe(int fd[2]);
				int		fork();
				void	pop(int fd);
				void	close(int fd);
				void	closedir();
				int		unlink(const string& path);
				void	wait(int *wait_data);
				void	reset();
				bool	isOk(size_t index);
				void	shutDownPipes(size_t index);
				void	setCGIEventCounter();
				void	removeCGIEvent(size_t index);
		};
		EventManager();
		~EventManager();
		void	setupServer();
		void	startServer();
		void	stop();
		void	addSpEvent();
		void	removeSpEvent();
		void	check();
		WebServer			&getConfig();
		Block				&getHost(size_t index);
		map<string, json>	&getSessions();
		int		getFd(size_t index);
		json	getData(size_t index);
		void	setPollEvent(size_t index, int event);
		int		getRevent(size_t index);
		storage	isfree();
		void	createLinkEvent(size_t index, json input);
		void	createEvent(iotype type, json input);
		size_t	addNewFd(pollfd pfd, json metadata, storage store);
		void	removeFd(size_t index);
		void	mark(size_t	idnex);
		void	addToFreeQueue(const Event &ev);
		void	runEvents();
		void	swapQueue();
		json	toJson();

		DIR		*getDir(size_t index);

		void	add_dir(size_t index, DIR * dir);
		void	add_fd(size_t index, int fd);
		void	add_fname(size_t index, const string &path);
		void	add_pid(size_t index, pid_t pid);
		void	pop(size_t index, int fd);
		
		void	clean_fd(size_t index, int fd);
		void	clean_dir(size_t index);
		int		clean_fname(size_t index, const string &path);
		void	clean_pid(size_t index, int *wait_data);
		void	reset_data(size_t index);
		bool	isOk(size_t index);
		void	shutDownPipes(size_t index);
		void	setCGIEventCounter(size_t index);
		void	removeCGIEvent(size_t index);
	private:
		vector<pollfd>		_fds;
		vector<json>		_metadata;
		vector<size_t>		_free_space;
		vector<DIR*>		_opend_dirs;
		size_t				_special_event;
		vector<Event>		_queue[2];
		int					_current_queue;
		bool				_running;
		WebServer			_config;
		map<string, json>	_sessions;
};

void		getIpPort(sockaddr_in &info, json &data);
std::string	generateRandom(int num);

#endif