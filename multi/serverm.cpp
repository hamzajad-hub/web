/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   serverm.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: feljourb <feljourb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 23:24:45 by feljourb          #+#    #+#             */
/*   Updated: 2025/12/09 16:38:37 by feljourb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "serverm.hpp"
#include "../includes/router.hpp"
#include "../includes/response.hpp"
#include "HttpRequest.hpp"


Serverm::Serverm() : _router(NULL) {}

Serverm::~Serverm() {
	// listen sockets
	for (size_t i = 0; i < _listen_fd.size(); i++)
		close(_listen_fd[i]);
	// client sockets
	for (size_t i = 0; i < _fds.size(); i++) {
		int fd = _fds[i].fd;

		if (!isListenFd(fd)) {
			close(fd);
		}
	}
}

void Serverm::setRouter(Router* router)
{
	// router->printrouters(); // Debug: print loaded servers
	_router = router;
}

bool	Serverm::createSocket(std::vector<int> ports) {

	for (size_t i = 0; i < ports.size(); i++) {
		
		int fd = socket(AF_INET, SOCK_STREAM, 0);
		if (fd < 0) {
			std::cerr << "Error: socket creation failed" << std::endl;
			return false;
		}
		int yes = 1;
		if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) < 0) {
			std::cerr << "Error: setsockopt" << std::endl;
			close(fd);
			return false;
		}
		int flags = fcntl(fd, F_GETFL, 0);
		if (flags == -1) {
			std::cerr << "Error: fcntl F_GETFL failed" << std::endl;
			close(fd);
			return false;
		}
		if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1) {
			std::cerr << "Error: fcntl F_SETFL failed" << std::endl;
			close(fd);
			return false;
		}

		struct sockaddr_in address;
		std::memset(&address, 0, sizeof(address));
		address.sin_family = AF_INET;
		address.sin_addr.s_addr = INADDR_ANY;
		address.sin_port = htons(ports[i]);

		if (bind(fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
			std::cerr << "bind failed" << std::endl;
			close(fd);
			return false;
		}

		if (listen(fd, SOMAXCONN) < 0) {
			std::cerr << "Error: listen failed" << std::endl;
			close(fd);
			return false; 
		}
		// for knowing the fd_servers 
		_listen_fd.push_back(fd);

		struct pollfd servers_poll;
		servers_poll.fd = fd;
		servers_poll.events = POLLIN;
		servers_poll.revents = 0;

		_fds.push_back(servers_poll);

		std::cout << "Server now is listening on port " << ports[i]  << "..." << std::endl;
	}

	return true;
}

void	Serverm::handleNewConnection(int listen_fd) {

	while (true) {
		int client_fd = accept(listen_fd, NULL, NULL);
		if (client_fd < 0) {
			if (errno == EAGAIN || errno == EWOULDBLOCK)
				break ;
			std::cerr << "Error: accept() failed" << std::endl;
			return ;
		}

		// Make client non-blocking
		int flags = fcntl(client_fd, F_GETFL , 0);
		if (flags == -1) {
			std::cerr << "Error: fcntl(F_GETFL) failed for client_fd" << std::endl;
			close(client_fd);
			continue ;
		}

		if (fcntl(client_fd, F_SETFL , flags | O_NONBLOCK) == -1) {
			std::cerr << "Error: fcntl(F_SETFL) failed for client_fd" << std::endl;
			close(client_fd);
			continue ;
		}

		struct pollfd client_poll;
		client_poll.fd = client_fd;
		client_poll.events = POLLIN;
		client_poll.revents = 0;

		_fds.push_back(client_poll);
	}
}

request_t to_request_t(const HttpRequest &httpReq)
{
	// httpReq.printHeaders();

	// std::cout<<"uri:::"<<httpReq.getPath()<<std::endl;
	request_t req;
	req.method = httpReq.getMethod();
	req.uri = httpReq.getPath();
	req.http_version = httpReq.getVersion();
	req.headers = httpReq.getHeaders();
	req.body = httpReq.getBody();
	return req;
}

//cookes

std::string extractSessionId(const std::string &cookie)
{
    size_t pos = cookie.find("session_id=");
    if (pos == std::string::npos)
        return "";

    size_t end = cookie.find(";", pos);
    return cookie.substr(pos + 11, end - (pos + 11));
}

std::string Serverm::buildResponse(HttpRequest &req)
{

	(void)req;
    // Guard: router must être injecté depuis main
    if (!_router) {
        std::string body = "Internal Server Error: no router configured\n";
        std::ostringstream oss;
        oss << "HTTP/1.1 500 Internal Server Error\r\n"
            << "Content-Length: " << body.size() << "\r\n"
            << "Content-Type: text/plain\r\n"
            << "\r\n"
            << body;
        return oss.str();
    }

    try {
		request_t native_req = to_request_t(req);
		server srv = _router->selectServer(native_req);
		location loc = _router->selectLocation(srv, native_req.uri);


		// 🧁 COOKIE HANDLING (DEBUT)

		std::string session_id;
			
		if (native_req.headers.count("Cookie"))
		{
			session_id = extractSessionId(native_req.headers["Cookie"]);
			std::cout << "Cookie reçu: " << session_id << std::endl;
		}

        Response resp;
		resp.setsession_id(session_id);
		resp.handle_req(loc, srv, &native_req);
        
		std::string raw = resp.getRawResponse();

        return raw;
    }
    catch (const std::exception &e) {
        std::string body = std::string("Internal Srver Error: ") + e.what() + "\n";
        std::ostringstream oss;
        oss << "HTTP/1.1 500 Internal Server Error\r\n"
            << "Content-Length: " << body.size() << "\r\n"
            << "Content-Type: text/plain\r\n"
            << "\r\n"
            << body;
        return oss.str();
    }
    catch (...) {
        std::string body = "Internal Server Error: unknown\n";
        std::ostringstream oss;
        oss << "HTTP/1.1 500 Internal Server Error\r\n"
            << "Content-Length: " << body.size() << "\r\n"
            << "Content-Type: text/plain\r\n"
            << "\r\n"
            << body;
        return oss.str();
    }

}


void	Serverm::readClientRequest(int i)
{

	char Buffer[4096];
	int fd = _fds[i].fd;
	ssize_t byte = recv(fd, Buffer, sizeof(Buffer) - 1, 0);

	try {
		// number of bytes read successfully
	if (byte > 0) {

		_active_request[fd].appendRawData(Buffer, static_cast<size_t>(byte));
		// PHASE 1: HEADERS
		if (!_active_request[fd].headerParsed())
		{
			if (_active_request[fd].isHeaderComplete()) {
				_active_request[fd].parseRequest();
				_active_request[fd].setHeadersParsed(true);
			}
			else
				return ;
		}
		// PHASE 2: BODY
		if (_active_request[fd].headerParsed() && !_active_request[fd].requestComplete()) {
			bool Done = false;
			if (_active_request[fd].getBodyType() == HttpRequest::NONE)
				_active_request[fd].setRequestComplete(true);

		// Content-Length body
			else {
				if (_active_request[fd].getBodyType() == HttpRequest::LENGTH)
					Done = _active_request[fd].parseBodyContentLength();

				else if (_active_request[fd].getBodyType() == HttpRequest::CHUNKED)
					Done = _active_request[fd].parseBodyChunks();

				if (!Done)
					return ;
				_active_request[fd].setRequestComplete(true);
			}
		}
	//PHASE 3: prepare RESPONSE
		if (_active_request[fd].requestComplete())
		{
			std::string response = buildResponse(_active_request[fd]);
			// std::string response =
			// 	"HTTP/1.1 200 OK\r\n"
			// 	"Content-Length: 5\r\n"
			// 	"\r\n"
			// 	"Hello";
			_response_list[fd] = response;
			_fds[i].events = POLLOUT;
			// reset HttpRequest for future requests
			_active_request[fd].clearState();
			return ;
		}
	}
		

	// client closed the connection
	else if (byte == 0) {
		std::cerr << "client disconnected: (fd: " << fd << ")." << std::endl;
		close(fd);
		_active_request.erase(fd);
		_response_list.erase(fd);
		_fds.erase(_fds.begin() + i);
	}
	// error or nothing available
	else {

			std::cerr << "Recv error on fd: " << fd << std::endl;
			close(fd);
			_active_request.erase(fd);
			_response_list.erase(fd);
			_fds.erase(_fds.begin() + i);

	}
	} catch(const std::exception& e) {
		std::cerr << e.what() << std::endl;

		close(fd);
		_active_request.erase(fd);
		_response_list.erase(fd);
		_fds.erase(_fds.begin() + i);
	}
}

void	Serverm::sendClientResponse(int i) {

	int fd = _fds[i].fd;
	std::string& response_send = _response_list[fd];
	ssize_t byteSize = send(fd, response_send.c_str(), response_send.size(), 0);

	if (byteSize > 0)
		response_send.erase(0, byteSize);
	// client closed the connection
	else if (byteSize == 0) {
		close(fd);
		_response_list.erase(fd);
		_active_request.erase(fd);
		_fds.erase(_fds.begin() + i);
		return ;
	}
	else if (byteSize == -1) {
			std::cout << "send error" << std::endl;
			close(fd);
			_response_list.erase(fd);
			_active_request.erase(fd);
			_fds.erase(_fds.begin() + i);
			return ;
	}
	if (response_send.empty()) {
		std::cout << "Response fully sent to fd: " << fd << std::endl;
		close(fd);
		_response_list.erase(fd);
		_active_request.erase(fd);
		_fds.erase(_fds.begin() + i);
	}
}

bool Serverm::isListenFd(int fd) {
	for (size_t i = 0; i < _listen_fd.size(); i++) {
		if (_listen_fd[i] == fd)
			return true;
	}
	return false;
}

void	Serverm::run(void) {

	while (true) {
		int activity = poll(_fds.data(), _fds.size(), -1);
		if (activity < 0) {
			std::cerr << "Error: poll failed\n";
			break;
		}

		for (int i = _fds.size() - 1; i >= 0; i--) {
			if (_fds[i].revents & POLLIN) {
				if (isListenFd(_fds[i].fd))
					handleNewConnection(_fds[i].fd);
				else
					readClientRequest(i);
			}
			if (_fds[i].revents & POLLOUT) {
				sendClientResponse(i);
			}
		}
	}
}
