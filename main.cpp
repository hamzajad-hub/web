#include "./includes/config.hpp"
#include "./includes/server.hpp"
#include "./includes/location.hpp"
#include "./includes/router.hpp"
#include "./includes/response.hpp"

#include "./multi/serverm.hpp"
#include "./multi/HttpRequest.hpp"


class Serverm;


void printAllServerPorts(const std::vector<server> &servers)
{
    for (size_t i = 0; i < servers.size(); ++i)
    {
        const std::map<std::string, int> &host_ports = servers[i].getHostPorts();
        std::cout << "Server " << i + 1 << " ports:" << std::endl;
        for (std::map<std::string, int>::const_iterator it = host_ports.begin(); it != host_ports.end(); ++it)
        {
            std::cout << "  Host: " << it->first << " -> Port: " << it->second << std::endl;
        }
        std::cout << std::endl;
    }
}
std::vector<int> collectAllPorts(std::vector<server> servers)
{
    std::vector<int> ports;
    for (size_t i = 0; i < servers.size(); i++)
    {
        std::vector<int> serverPorts = servers[i].getPortsConf();
        ports.insert(ports.end(), serverPorts.begin(), serverPorts.end());
    }
    return ports;
}

int main(int ac, char **av)
{

    
    if (ac != 2)
    {
        std::cerr << "Usage: " << av[0] << " <config_file_path>" << std::endl;
        return 1;
    }
    try
    {
        config conf(av[1]);
        const std::vector<server> &servers = conf.getServers();

        Router router(servers);
        Serverm servm;
        servm.setRouter(&router);
        std::vector<int> ports = collectAllPorts(servers);
        if (!servm.createSocket(ports)) {
            std::cerr << "Failed to create server socket" << std::endl;
            return 1;
        }

        servm.run();
        return 0;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
