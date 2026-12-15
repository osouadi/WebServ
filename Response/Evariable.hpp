#ifndef EVARIABLE_HPP
#define EVARIABLE_HPP

#include "Response.hpp"

class   Response;

class Evariable
{
    private:
        char								**env;
        std::map<std::string, std::string>	mymap;
    public:
        Evariable(Response &response);
        ~Evariable(void);
		void	setenv(void);
		char	**getenv(void);
};

#endif