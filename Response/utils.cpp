#include "Response.hpp"

std::string	removeExtraS(std::string path)
{
	int i = 0;
	std::string	newpath;

    while (path[i])
    {
        newpath.append(1, path[i]);
        if (path[i] == '/')
        {
            while (path[i] == '/')
                i++;
        }
        else
            i++;
    }
    return (newpath);
}

std::string	generateRandom(int num)
{
	int			i = 0;
	std::string	newstr;
	const std::string	printable =
		"!\"#$%&'()*+,-."
		"0123456789"
		":<=>?@"
		"ABCDEFGHIJK\"LMNOPQRSTUVWXYZ"
		"[\\]^_`"
		"abcdefghijklmnopqrstuvwxyz"
		"{|}~";

	while (i < num)
	{
		newstr += printable[rand() % printable.size()];
		i++;
	}
	return (newstr);
}