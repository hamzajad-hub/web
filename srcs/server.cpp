#include "../includes/server.hpp"

server::server()
:
root_default("./www"),
index_default("index.html"),
    max_body_size(1048576),  // 1MB
    Autoindex_default(false)
    
{}
server::~server()
{}  


//setters

void    server::addHostPort(const std::string &host, int port)
{
    port_con.push_back(port);
    this->host_ports[host] = port;
}

void    server::setServerNames(std::string names)
{
    this->server_names = names;
}

void    server::setRootDefault(std::string root)
{
    this->root_default = root;
}

void    server::setIndexDefault(std::string index)
{
    this->index_default = index;
}

void    server::setErrorPage(int code, std::string path)
{
    this->error_pages[code] = path;
}

void    server::setMaxBodySize(size_t size)
{
    this->max_body_size = size;
}


void    server::addLocation(location loc)
{
    this->locations.push_back(loc);
}


void    server::setAutoindexDefault(bool autoindex)
{
    this->Autoindex_default = autoindex;
}

//getters

std::map<std::string, int> server::getHostPorts() const
{
    return this->host_ports;
}

std::string server::getServerNames() const
{
    return this->server_names;
}

std::string server::getRootDefault() const
{
    return this->root_default;
}

std::string server::getIndexDefault() const
{
    return this->index_default;
}

std::map<int, std::string> server::getErrorPages() const
{
    return this->error_pages;
}

size_t server::getMaxBodySize() const
{
    return this->max_body_size;
}

const std::vector<location>& server::getLocations() const
{
    return this->locations;
}


bool     server::getAutoindexDefault() const
{
	return this->Autoindex_default;
}

std::vector<int> server::getPortsConf() const {
	return (this->port_con);
}


//print server info
void    server::printInfo() const
{
    std::cout << "Server Info:" << std::endl;
    std::cout << "Ports: ";
    for (std::map<std::string, int>::const_iterator it = host_ports.begin(); it != host_ports.end(); ++it)
    {
        std::cout << it->first << ":";
        std::cout << it->second << " ";

    }
    std::cout << std::endl;

    std::cout << "Server Names: ";
    for (size_t i = 0; i < server_names.size(); ++i)
        std::cout << server_names[i] << " ";
    std::cout << std::endl;

    std::cout << "Root Default: " << root_default << std::endl;
    std::cout << "Index Default: " << index_default << std::endl;
    std::cout << "Max Body Size: " << max_body_size << std::endl;
    std::cout << "Autoindex Default: " << (Autoindex_default ? "on" : "off") << std::endl;

    std::cout << "Error Pages:" << std::endl;
    for (std::map<int, std::string>::const_iterator it = error_pages.begin(); it != error_pages.end(); ++it)
    {
        std::cout << "  " << it->first << " -> " << it->second << std::endl;
    }

    std::cout << "Locations:" << std::endl;
    for (size_t i = 0; i < locations.size(); ++i)
    {
        std::cout << "  Location " << i + 1 << ":" << std::endl;
        std::cout << "    Path: " << locations[i].getPath() << std::endl;
        locations[i].printInfo();
    }
}