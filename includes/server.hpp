#ifndef SERVER_HPP
#define SERVER_HPP

#include "common.hpp"
#include "location.hpp"


class server
{
    private:

        std::vector<int> port_con;
        std::map<std::string, int> host_ports;
        std::string server_names;
        std::string root_default;
        std::string index_default;
        std::map<int, std::string> error_pages;
        size_t max_body_size;
        std::vector<location> locations;
        bool     Autoindex_default;



    public:
        server();
        ~server();


        //setters
        void    addHostPort(const std::string &host, int port);
        void    setServerNames(std::string names);
        void    setRootDefault(std::string root);
        void    setIndexDefault(std::string index);
        void    setErrorPage(int code, std::string path);
        void    setMaxBodySize(size_t size);
        void    addLocation(location loc);
        void    setAutoindexDefault(bool autoindex);
        //getters
        std::map<std::string, int> getHostPorts() const;
        std::string getServerNames() const;
        std::string getRootDefault() const;
        std::string getIndexDefault() const;
        std::map<int, std::string> getErrorPages() const;
        size_t getMaxBodySize() const;
        const std::vector<location>& getLocations() const;
        bool     getAutoindexDefault() const;

        std::vector<int> getPortsConf() const;



        //print server info 
        void    printInfo() const;
};

#endif