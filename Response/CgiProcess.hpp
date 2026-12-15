#ifndef CGIPROCESS_HPP
#define CGIPROCESS_HPP

#include "Response.hpp"

class	Response;

void    executCgi(Response &respo);
void    ReadCgiOutput(Response &response);
void 	writToCGI(Response &response);
void	setAfterWritToCGI(Response &response);

#endif