#include"../includes/router.hpp"

Router::Router(const std::vector<server> &servers) : servers(servers) {
    std::cout << "Router constructed with " << this->servers.size() << " servers" << std::endl;
}           


int searsh_host_port(const std::map<std::string, int> &host_ports, const std::string &host_request)
{
    //split host_port into host and port
    size_t colon_pos = host_request.find(':');
    std::string host;
    int port;
    if (colon_pos != std::string::npos)
    {
        host = host_request.substr(0, colon_pos);
        port = std::atoi(host_request.substr(colon_pos + 1).c_str());
    }
    else
    {
        host = host_request;
        port = 80; //default port
    }
    //search host and port in host_ports
    std::map<std::string, int>::const_iterator it = host_ports.find(host);
    if (it != host_ports.end() && it->second == port)
        return 1;
    return 0;
}

int searsh_server_name(const std::string &server_names, const std::string &server_name_request)
{
    //split server_names into vector
    std::istringstream ss(server_names);
    std::string name;
    while (ss >> name)
    {
        if (name == server_name_request)
            return 1;
    }
    return 0;
}

const server& Router::selectServer(const request_t &req) const
{

    const server &first_serv = servers.front();
    for (std::vector<server>::const_iterator it = servers.begin(); it != servers.end(); ++it)
    {
        const server &srv = *it;
        const std::map<std::string, int> &host_ports = srv.getHostPorts();
        if(searsh_host_port(host_ports ,req.headers.at("Host")))
            return srv;
    }
    return first_serv;
} 


location Router::selectLocation(const server &srv, const std::string &uri)
{
    const std::vector<location> &locations = srv.getLocations();

    if (locations.empty())
        throw std::runtime_error("No locations defined for server");

    const location *best = NULL;
    size_t best_len = 0;

    for (std::vector<location>::const_iterator it = locations.begin(); it != locations.end(); ++it)
    {
        const location &loc = *it;
        const std::string &path = loc.getPath();
        if (uri.compare(0, path.size(), path) == 0)
        {
            if (path.size() > best_len)
            {
                best = &loc;
                best_len = path.size();
            }
        }
    }
    if (best)
    {
        return *best;
    }
    return locations.front();
}


std::vector<server> Router::getServers()const
{
    return this->servers;
}

void Router::printrouters() const
{
    std::cout << "Router contains " << servers.size() << " servers:" << std::endl;
    for (size_t i = 0; i < servers.size(); ++i)
    {
        std::cout << "Server " << i + 1 << ":" << std::endl;
        servers[i].printInfo();
    }
}