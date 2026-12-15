#ifndef RESPONSE_HPP
# define RESPONSE_HPP

# include "../multiplexing.hpp"
# include <sys/stat.h>
# include "CgiProcess.hpp"
# include "Evariable.hpp"

# define	ISDIRE			1
# define	ISFILE			2
# define	BUFFER_SIZE		8000
# define	NUMBER_LISTING 5
# define	SESSION_TIMEOUT 30

class Response
{
	private:
	public:
		Response(json &request, Block blue_print, std::map<std::string, json>	&sess, EventManager::Event &event);
		Response(json &jsonValue, std::map<std::string, json> &sess, EventManager::Event &ev);
        ~Response(void);
		unsigned long				bytesSent;
		unsigned long				normalSize;
		unsigned long				bodySize;
		char						**env;
		char						**arv;
		DIR							*myDirectory;
		int							status_code;
		int							type;
		int							pid;
		bool						haveHeaderFormat;
		bool						sendStatus;
		bool						removeHeaders;
		bool						timeOut;
		bool						icanRead;
		bool						icanReadListing;
		std::map<std::string, json>	&sessions;
		std::map<std::string, int>	arryFilesO;
		EventManager::Event			&event;
		std::string					emptyLine;
		std::string					buffer;
		std::string					path;
		std::string					OldPath;
		std::string					Query_string;
		std::string					Path_info;
		std::string					statusText;
		std::string					extension;
		std::string					cgiFile;
		std::string					contentType;
		std::string					Cookie;
		std::string					location;
		std::string					BufferListingDName;
		Block						blue_print;
		json						&request;
		json						filesToCloseJ;
		json						arryFilesOJ;
		std::string	generateHttpHeaders(void);
		std::string	getDate(void);
		std::string	generateHttpErrorPage(std::string statusCode);
		std::string	getContentType(void);
		std::string	getContentLength(void);
		std::string	checkNewurl(std::string url, std::string newPath);
        int			findeErrorPage(void);
		int			searchInMap(void);
        int			checkfile(void);
        int			findQuery(std::string real, std::string &newstr);
		int			fillinfo(void);
        int			checkForIndexFiles(void);
		int			readStaticFileForSession(std::string FileName);
		void	    removeCgiHeaders(void);
		void	    eventRequeue(void);
		void		checkDirUpload(void);
        void		setResponseMembers(void);
		void		markAsInvalid(void);
		void		postInDir(void);
        void		parsURL(void);
        void		isPathSafe(void);
        int			pathType(void);
        void		parsPath(void);
        void		findExtensions(std::string str);
		void		treatExFilAndDer(void);
		void		PosteStaticFile(void);
        void		readStaticFile(std::string FileName);
		void		free(void);
        void		getContentFile(void);
		void		listDir(void);
		void		Delete(void);
		void		DeleteStaticFile(std::string fileName);
		void		PostMethod(void);
		void		splitInfo(void);
		void		closeFile(std::string name);
		void		trackedFiles(void);
		int			SendBuffer(void);
		void		updateStatusCode(int statusCode);
		void		searchForAnyQuary(size_t size, size_t index);
		void		toValue(json &Data);
		void		setOFiles(json &Data);
		void		getOFiles(json &Data);
		void		fillOtherHeaders(void);
		std::string	findCookie(std::string cookies);
		void		otherCookies(std::string &header);
		json		toJson(void);
		void		generateFirstPartFromListingD(void);
		void		generateSecondPartFromListingD(void);
		void		verifyStaticFile(void);
		void		treatException(const std::exception &e);
};

#endif