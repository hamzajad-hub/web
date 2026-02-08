#ifndef CGIHANDLER_HPP
#define CGIHANDLER_HPP

#include "common.hpp"

class CgiHandler {
public:
    CgiHandler(std::string _path, std::string _method, std::string _extention,
               std::string _body, std::map<std::string, std::string> _headers);
    ~CgiHandler();

    void handleRequest();
    std::string getResponseBody() const;
    int getStatusCode() const;

private:
    void executeCgi();
    void checkTimeout();

    std::string cgiPath;
    std::string requestMethod;
    std::string cgiExtention;
    std::string requestBody;
    std::map<std::string, std::string> headers;

    std::string responseBody;
    int statusCode;
    pid_t cgiPid;
    time_t startTime;
};

#endif // CGIHANDLER_HPP
