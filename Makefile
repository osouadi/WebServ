NAME = webserv

TMP = '"/goinfre/"'

FLAG = -Wextra -Werror -Wall -std=c++98 -DTMP=$(TMP)


RESPONSESRC =	Response/Response.cpp	\
				Response/Evariable.cpp \
				Response/CgiProcess.cpp \
				Response/utils.cpp


SERVERSRC = Event.cpp \
			EventManager.cpp \
			request.cpp

CONFIGSRC =	Webserv.cpp \
			Config.cpp \
			Block.cpp \
			helperFuncs.cpp \
			parseListen.cpp \
			checkSimilarity.cpp \
			directiveFuncs.cpp

JSONSRC = Json.cpp

JSONVALUESRC = JsonValue.cpp


RESPONSEHDR =	Response/Response.hpp	\
				Response/Evariable.hpp \
				Response/CgiProcess.hpp


SERVERHDR = multiplexing.hpp

CONFIGHDR = blue_prints.hpp

JSONHDR = Json.hpp

JSONVALUEHDR = JsonValue.hpp

RESPONSEOBJ = $(RESPONSESRC:.cpp=.o)

SERVEROBJ = $(SERVERSRC:.cpp=.o)

CONFIGOBJ = $(CONFIGSRC:.cpp=.o)

JSONOBJ = $(JSONSRC:.cpp=.o)

JSONVALUEOBJ = $(JSONVALUESRC:.cpp=.o)

all : $(NAME)

$(NAME) : main.cpp $(JSONVALUEOBJ) $(JSONOBJ) $(CONFIGOBJ) $(SERVEROBJ) $(RESPONSEOBJ)
	c++ $(FLAG) $^ -o $@

$(JSONVALUEOBJ):%.o : %.cpp $(JSONVALUEHDR)
	c++ $(FLAG) -c $< -o $@

$(JSONOBJ):%.o : %.cpp $(JSONVALUEHDR) $(JSONHDR)
	c++ $(FLAG) -c $< -o $@

$(CONFIGOBJ):%.o : %.cpp $(JSONVALUEHDR) $(JSONHDR) $(CONFIGHDR)
	c++ $(FLAG) -c $< -o $@

$(SERVEROBJ):%.o : %.cpp $(JSONVALUEHDR) $(JSONHDR) $(CONFIGHDR) $(SERVERHDR)
	c++ $(FLAG) -c $< -o $@

$(RESPONSEOBJ):%.o : %.cpp $(JSONVALUEHDR) $(JSONHDR) $(CONFIGHDR) $(SERVERHDR) $(RESPONSEHDR)
	c++ $(FLAG) -c $< -o $@

clean:
	rm -f $(JSONVALUEOBJ) $(JSONOBJ) $(CONFIGOBJ) $(SERVEROBJ) $(REQUESTOBJ) $(RESPONSEOBJ)

fclean : clean
	rm -f $(NAME)

re : fclean all
