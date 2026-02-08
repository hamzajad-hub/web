#ifndef ROUTER_HPP
#define ROUTER_HPP

#include "common.hpp"
#include "server.hpp"
#include "location.hpp"

class Router
{
    private:
        std::vector<server> servers;

    public:
        Router(const std::vector<server> &servers);
        const server &selectServer(const request_t &req) const;
        location selectLocation(const server &srv, const std::string &uri);

        std::vector<server> getServers() const;

        void printrouters() const;
};

#endif