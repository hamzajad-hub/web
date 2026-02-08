/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HttpRequest.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asmae <asmae@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 18:55:55 by feljourb          #+#    #+#             */
/*   Updated: 2025/12/10 18:20:06 by asmae            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HTTPREQUEST_HPP
#define HTTPREQUEST_HPP

#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <poll.h>
#include <sstream>
#include <exception>
#include <cerrno>
#include <cstdlib>




class HttpRequest {
public:
    enum BodyType { NONE, CHUNKED, LENGTH };

private:
	std::string							_raw_request_buffer;
	std::string							_method;
	std::string							_path;
	std::string							_version;
	std::map<std::string, std::string>	_headers;
	std::string							_body;
	size_t								_content_length;
	bool								_has_Content_Length;
	bool								_is_Chunked;
	BodyType							_body_type;
	bool								_headers_parsed;
	bool								_request_complete;
	// state machine part
	enum BodyState { CHUNK_SIZE, CHUNK_DATA, CHUNK_END };
	BodyState							_chunk_state;
	size_t								_chunk_size;
	size_t								_pos;
	bool								_initializer;
	// methode
	void	checkTE();
	void	checkContentLength();

public:

	HttpRequest();
	~HttpRequest();

// getters useful for asmae:
	std::string getMethod() const;
	std::string getPath() const;
	std::string getVersion() const;
	std::string getHeaders(const std::string &key) const;
	std::string getBody() const;
	size_t		getContentLentgh() const;
	bool		isChunked() const;
	std::map<std::string, std::string> getHeaders() const;
	void printHeaders() const;

	
	bool	headerParsed() const;
	void	setHeadersParsed(bool b);
	bool	requestComplete() const;
	void	setRequestComplete(bool b);
	int		getBodyType() const;

	void	appendRawData(const char* data, size_t length);
	bool	isHeaderComplete();
	void	parseRequest();
	void	parseStartLine(std::string &firstLine);
	void	parseHeaders(std::string &headersLine);
	void	validateHeaders();
	bool	parseBodyContentLength();
	void	appendBody(size_t startBody);
	bool	parseBodyChunks();
	void	clearState();

	// void	checkTE();
	// void	checkContentLength();

};

#endif