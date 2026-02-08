/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   serverm.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: feljourb <feljourb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 23:15:19 by feljourb          #+#    #+#             */
/*   Updated: 2025/12/09 16:37:22 by feljourb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVERM_HPP
#define SERVERM_HPP

#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h> // close()
#include <cstring>
#include <fcntl.h>
#include <poll.h>
#include <vector>
#include <cerrno>
#include <stdio.h>
#include <map>
#include "HttpRequest.hpp"



#include "../includes/config.hpp"
#include "../includes/server.hpp"
#include "../includes/location.hpp"
#include "../includes/router.hpp"
#include "../includes/response.hpp"
#include "../includes/common.hpp"

class Router; // Forward declaration
class HttpRequest; // Forward declaration
class Response; // Forward declaration
class server; // Forward declaration
class location; // Forward declaration
class config; // Forward declaration
class CgiHandler; // Forward declaration

class Serverm {
private:
	// int 						_serverm_fd;
	std::vector<int>			_listen_fd;
	std::vector<struct pollfd> _fds;
	std::map<int, std::string> _response_list;
	std::map<int, HttpRequest> _active_request;

	Router* _router;
public:
	Serverm();
	~Serverm();

	bool		createSocket(std::vector<int> ports);
	void		handleNewConnection(int listen_fd);
	void		readClientRequest(int i);
	std::string	buildResponse(HttpRequest &req);
	void		sendClientResponse(int i);
	void		run(void);
	bool 		isListenFd(int fd);

	void		setRouter(Router* router);
} ;

#endif