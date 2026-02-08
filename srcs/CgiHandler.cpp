#include "../includes/CgiHandler.hpp"

// ------------------- Implementation -------------------

static pid_t g_cgi_pid = -1;

CgiHandler::CgiHandler(std::string _path, std::string _method, std::string _extention,
                       std::string _body, std::map<std::string, std::string> _headers)
    : cgiPath(_path), requestMethod(_method), cgiExtention(_extention), requestBody(_body), headers(_headers), statusCode(200)
{}

CgiHandler::~CgiHandler()
{
    if (cgiPid != -1) {
        kill(cgiPid, SIGKILL);
        waitpid(cgiPid, NULL, 0);
    }
}

std::string CgiHandler::getResponseBody() const 
{
    return responseBody;
}

int CgiHandler::getStatusCode() const { return statusCode; }

void cgiTimeoutHandler(int)
{
    if (g_cgi_pid > 0)
        kill(g_cgi_pid, SIGKILL);
}


void CgiHandler::executeCgi()
{
    int inPipe[2], outPipe[2], errPipe[2];
    char buffer[4096];
    int status;

    if (pipe(inPipe) || pipe(outPipe) || pipe(errPipe))
    {
        statusCode = 500;
        return;
    }

    signal(SIGALRM, cgiTimeoutHandler);

    cgiPid = fork();
    g_cgi_pid = cgiPid;

    if (cgiPid < 0)
    {
        statusCode = 500;
        return;
    }

    /* ================= CHILD ================= */
    if (cgiPid == 0)
    {
        dup2(inPipe[0], STDIN_FILENO);
        dup2(outPipe[1], STDOUT_FILENO);
        dup2(errPipe[1], STDERR_FILENO);

        close(inPipe[1]); close(outPipe[0]); close(errPipe[0]);

        std::string dir = cgiPath.substr(0, cgiPath.find_last_of('/'));
        std::string file = cgiPath.substr(cgiPath.find_last_of('/') + 1);

        if (chdir(dir.c_str()) != 0)
            exit(1);

        std::vector<char*> args;
        if (cgiExtention == ".py")
            args.push_back((char*)"/usr/bin/python3");
        else if (cgiExtention == ".php")
            args.push_back((char*)"/usr/bin/php");

        args.push_back((char*)file.c_str());
        args.push_back(NULL);

        std::vector<std::string> envStr;
        envStr.push_back("GATEWAY_INTERFACE=CGI/1.1");
        envStr.push_back("REQUEST_METHOD=" + requestMethod);

        std::ostringstream oss;
        oss << requestBody.size();
        envStr.push_back("CONTENT_LENGTH=" + oss.str());

        if (headers.count("Content-Type"))
            envStr.push_back("CONTENT_TYPE=" + headers["Content-Type"]);

        std::vector<char*> env;
        for (size_t i = 0; i < envStr.size(); i++)
            env.push_back((char*)envStr[i].c_str());
        env.push_back(NULL);

        execve(args[0], &args[0], &env[0]);
        exit(1);
    }

    /* ================= PARENT ================= */
    close(inPipe[0]);
    close(outPipe[1]);
    close(errPipe[1]);

    if (requestMethod == "POST")
        write(inPipe[1], requestBody.c_str(), requestBody.size());
    close(inPipe[1]);

    alarm(5); //timeout CGI

    std::ostringstream output, error;

    while (read(outPipe[0], buffer, sizeof(buffer) - 1) > 0)
        output << buffer;
    while (read(errPipe[0], buffer, sizeof(buffer) - 1) > 0)
        error << buffer;

    close(outPipe[0]);
    close(errPipe[0]);

    alarm(0);
    waitpid(cgiPid, &status, 0);

    if (WIFSIGNALED(status))
    {
        statusCode = 408;
        responseBody = "Request Timeout";
    }
    else if (WEXITSTATUS(status) != 0)
    {
        statusCode = 500;
        responseBody = error.str();
        if (responseBody.empty())
            responseBody = "Internal Server Error";
    }
    else
    {
        statusCode = 200;
        responseBody = output.str();
    }
}


void CgiHandler::checkTimeout()
{
    const int TIMEOUT_LIMIT = 5;
    if (std::time(NULL) - startTime >= TIMEOUT_LIMIT)
    {
        kill(cgiPid, SIGKILL);
        statusCode = 408;
    }
}

void CgiHandler::handleRequest()
{
    executeCgi();
}
