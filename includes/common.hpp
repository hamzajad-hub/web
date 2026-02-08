#ifndef COMMON_HPP
#define COMMON_HPP

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <poll.h>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <fstream>
#include <dirent.h>
#include <ctime>
#include <cstdlib>   // pour exit()
#include <cstdio>    // pour perror()
#include <ctime>     // pour time()
#include <sstream> 
//kill
#include <string>
#include <map>
#include <vector>
#include <sstream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <ctime>
#include <iostream>

typedef struct request_s
{
    std::string method;
    std::string uri;
    std::string http_version;
    std::map<std::string, std::string> headers;
    std::string body;
} request_t;

struct Session
{
    std::string id;
    time_t last_access;
};


#endif