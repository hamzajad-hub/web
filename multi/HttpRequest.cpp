/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HttpRequest.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asmae <asmae@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 20:41:06 by feljourb          #+#    #+#             */
/*   Updated: 2025/12/10 18:20:14 by asmae            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "HttpRequest.hpp"

HttpRequest::HttpRequest() {
	_headers_parsed = false;
	_request_complete = false;
	_is_Chunked = false;
	_has_Content_Length = false;
	_body_type = NONE;
	_content_length = 0;
	// state machine
	_chunk_state = CHUNK_SIZE;
	_chunk_size = 0;
	_initializer = false;
	_pos = 0;
}

HttpRequest::~HttpRequest() {}

//getters

std::string HttpRequest::getMethod() const {
	return (_method);
}

std::string HttpRequest::getPath() const {
	return (_path);
}

std::string HttpRequest::getVersion() const {
	return (_version);
}

std::string HttpRequest::getBody() const {
	return (_body);
}

std::string HttpRequest::getHeaders(const std::string &key) const {
	std::map<std::string, std::string>::const_iterator it = _headers.find(key);
	if (it != _headers.end())
		return it->second;
	return "";
}

std::map<std::string, std::string> HttpRequest::getHeaders() const {
	return (_headers);
}

void HttpRequest::printHeaders() const {
	for (std::map<std::string, std::string>::const_iterator it = _headers.begin(); it != _headers.end(); ++it) {
		std::cout << it->first << ": " << it->second << std::endl;
	}
}




size_t	HttpRequest::getContentLentgh() const {
	return (_content_length);
}

bool	HttpRequest::isChunked() const {
	return (_is_Chunked);
}

// check if headers complete
bool	HttpRequest::headerParsed() const {
	return (_headers_parsed);
}

void	HttpRequest::setHeadersParsed(bool b) {
	_headers_parsed = b;
}

// check if request complete
bool	HttpRequest::requestComplete() const {
	return (_request_complete);
}

void	HttpRequest::setRequestComplete(bool b) {
	_request_complete = b;
}

int		HttpRequest::getBodyType() const {
	return (_body_type);
}

void	HttpRequest::appendRawData(const char* data, size_t length) { 
	this->_raw_request_buffer.append(data, length);
}

bool	HttpRequest::isHeaderComplete() {
	size_t marker = this->_raw_request_buffer.find("\r\n\r\n");
	if (marker != std::string::npos)
		return true;
	return false;	
}

void	HttpRequest::parseStartLine(std::string &firstLine) {
	std::istringstream iss(firstLine);
	if (!(iss >> _method >> _path >> _version))
		throw std::runtime_error("invalid request line");
}

void	HttpRequest::parseHeaders(std::string &headersLine) {
	std::istringstream stream(headersLine);
	std::string line;

	while (std::getline(stream, line)) {
		if (!line.empty() && line[line.size()-1] == '\r')
			line.erase(line.size()-1);

		size_t colon = line.find(':');
		if (colon == std::string::npos)
			continue ;

		for (size_t i = 0; i < colon; i++) {
			char c = line[i];
			if ((c >= 9 && c <= 13) || c == 32)
				throw std::runtime_error("bad request: whitespace in header name");
		}
		std::string key = line.substr(0, colon);
		std::string value = line.substr(colon+1);

		size_t start = value.find_first_not_of(" \t");
		if (start == std::string::npos)
			value.clear();
		else
			value = value.substr(start);

		size_t end = value.find_last_not_of(" \t");
		value = value.substr(0, end + 1);

		_headers[key] = value;
	}
}

void HttpRequest::checkTE() {
	std::string	te = _headers["Transfer-Encoding"];
	if (te != "chunked")
		throw std::runtime_error("501 Not Implemented: only chunked supported");
	_body_type = CHUNKED;
	_is_Chunked = true;
	
}

void HttpRequest::checkContentLength() {
	std::string cl = _headers["Content-Length"];
		errno = 0;
		char *end = NULL;
		long len = std::strtol(cl.c_str(), &end, 10);
		if (end == cl.c_str())
			throw std::runtime_error("400 Bad Request: invalid Content-Length");
		if (*end != '\0')
			throw std::runtime_error("400 Bad Request: invalid Content-Length");
		if (errno == ERANGE)
			throw std::runtime_error("400 Bad Request: Content-Length overflow");
		if (len < 0)
			throw std::runtime_error("400 Bad Request: negative Content-Length");
		_content_length = static_cast<size_t>(len);
		_has_Content_Length = true;
		_body_type = LENGTH;
}

void	HttpRequest::validateHeaders() {
	// check host
		if (!_headers.count("Host"))
			throw std::runtime_error("400 Bad Request: Host header missing.");
		if (_headers["Host"].empty())
			throw std::runtime_error("400 empty Host");
	if (this->_method == "POST") {

		if (_headers.count("Transfer-Encoding")) {
			checkTE();
			return ;
		}
		if (_headers.count("Content-Length"))
			checkContentLength();

		else 
			_body_type = NONE;

	}
}


// void HttpRequest::appendBody(size_t startBody) {
// 	_body = _raw_request_buffer.substr(startBody, _content_length);
// }

bool HttpRequest::parseBodyContentLength() {
	size_t bodyByte = _raw_request_buffer.size();
	if (bodyByte < _content_length)
		return (false);
	if (bodyByte == _content_length) {
		_body.append(_raw_request_buffer);
		_raw_request_buffer.clear();
		_request_complete = true;
		return (true);
	}
	if (bodyByte > _content_length)
		throw std::runtime_error("400 Bad Request: too much body data");

	return false;
}

bool	HttpRequest::parseBodyChunks() {

	while (true) {
	// STATE 1: READ CHUNK SIZE
		if (_chunk_state == CHUNK_SIZE) {

			size_t line_end = _raw_request_buffer.find("\r\n", _pos);
			if (line_end == std::string::npos)
				return (false);

			std::string hex = _raw_request_buffer.substr(_pos, line_end - _pos);

			errno = 0;
			char *endptr = NULL;
			long nbr_size = std::strtol(hex.c_str(), &endptr, 16);


			if (endptr == hex.c_str() || *endptr != '\0' || errno == ERANGE || nbr_size < 0)
				throw std::runtime_error("400 Bad Request: invalid chunk ");

			_chunk_size = static_cast<size_t>(nbr_size);

			_pos = line_end + 2;
			if (_chunk_size == 0) {
				if (_raw_request_buffer.size() < _pos + 2)
					return (false);
				if (_raw_request_buffer.substr(_pos, 2) != "\r\n")
					throw std::runtime_error("400 Bad request: bad final chunk");
				_raw_request_buffer.erase(0, _pos +2);
				_request_complete = true;
				return (true);
			}
			_chunk_state = CHUNK_DATA;
		}
		// STATE 2: READ CHUNK DATA
		if (_chunk_state == CHUNK_DATA) {
			size_t available = _raw_request_buffer.size() - _pos;
			if (available < _chunk_size)
				return false;

			_body.append(_raw_request_buffer.substr(_pos, _chunk_size));

			_pos += _chunk_size;
			if (_raw_request_buffer.size() < _pos + 2)
				return (false);
			if (_raw_request_buffer.substr(_pos, 2) != "\r\n")
				throw std::runtime_error("400 Bad Request: missing CRLF after chunk data");
			_pos += 2;
			_raw_request_buffer.erase(0, _pos);
			_pos = 0;
			_chunk_state = CHUNK_SIZE;
		}

	}
}

void	HttpRequest::parseRequest() {

	size_t		first_line = _raw_request_buffer.find("\r\n");
	std::string	startLine = _raw_request_buffer.substr(0, first_line);

	parseStartLine(startLine);

	size_t		endHeaders = _raw_request_buffer.find("\r\n\r\n");
	std::string	headersBloc = _raw_request_buffer.substr(first_line + 2, endHeaders - (first_line + 2));

	parseHeaders(headersBloc);
	validateHeaders(); // bash kan3raf lbodyType

	_raw_request_buffer.erase(0, endHeaders + 4);
}

void HttpRequest::clearState() {
	_raw_request_buffer.clear();
	_method.clear();	
	_path.clear();
	_version.clear();
	_headers.clear();
	_body.clear();

	_content_length = 0;
	_has_Content_Length = false;
	_is_Chunked = false;
	_body_type = NONE;
	_headers_parsed = false;
	_request_complete = false;
	_chunk_state = CHUNK_SIZE;
	_chunk_size = 0;
	_pos = 0;
	_initializer = false;
	
}
