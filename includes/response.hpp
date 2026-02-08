#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include "common.hpp"
#include "location.hpp"
#include "server.hpp"
#include  "CgiHandler.hpp"
class server;
class location;
class cgi;

class Response
{
    private:
        std::string http_version;
        int status_code;
        std::string status_message;
        std::map<std::string, std::string> headers;
        std::string body;

        std::string session_id; // For cookie handling
        std::map<std::string, Session> sessions;


    public:
        Response();
        ~Response();


        
    bool hasSession(const std::string &id) const
    {
        return sessions.find(id) != sessions.end();
    }

    // Ajouter une session
    void addSession(const std::string &id, const Session &s)
    {
        sessions[id] = s;
    }

    // Accéder à une session
    Session &getSession(const std::string &id)
    {
        return sessions[id];
    }


        void handle_req(location loc, server serv, request_t *req);
        void MethodGET(location loc, server serv, request_t *req);
        void MethodPost(location loc, server serv, request_t *req);
        int deletePath(const std::string &path);

	    std::string getHeader(const std::string &key) const;
        std::string getRawResponse() const;

        void setsession_id(std::string s_id);
        std::string getsession_id()const;

        void printResponse() const;

        void error_page(const server& serv);
};


#endif