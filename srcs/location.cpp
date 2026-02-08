/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   location.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asmae <asmae@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 14:20:01 by asmae             #+#    #+#             */
/*   Updated: 2025/12/07 23:23:20 by asmae            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../includes/location.hpp"


location::location()
{
    this->path = "";
    this->methods.push_back("GET");
    this->root = "";
    this->index = "index.html";
    this->AutoIndex = false;
    this->redirect_code = 0;
    this->redirect_url = "";
    this->upload_path = "";
    this->upload_enable = false;
    this->max_body_size = 1048576; //1MB
    this->error_pages.clear();
}

location::~location()
{
}

//setters
void    location::setPath(std::string path)
{
    this->path = path;
}

void    location::setMethods(std::vector<std::string> methods)
{
    this->methods = methods;
}

void    location::setRoot(std::string root)
{
    this->root = root;
}

void    location::setIndex(std::string index)
{
    this->index = index;
}

void    location::setAutoIndex(bool AutoIndex)
{
    this->AutoIndex = AutoIndex;
}

void    location::setRedirect(int code, std::string url)
{
    this->redirect_code = code;
    this->redirect_url = url;
}

void    location::setCGIMap(std::map<std::string, std::string> cgi_map)
{
    this->cgi_map = cgi_map;
}

void    location::setUploadPath(std::string path)
{
    this->upload_path = path;
}

void    location::setUploadEnable(bool enable)
{
    this->upload_enable = enable;
}

void    location::setMaxBodySize(size_t size)
{
    this->max_body_size = size;
}

void    location::setErrorPage(int code, std::string path)
{
    this->error_pages[code] = path;
}

//getters

std::string  location::getPath() const
{
    return this->path;
}

std::vector<std::string> location::getMethods() const
{
    return this->methods;
}

std::string location::getRoot() const
{
    return this->root;
}

std::string location::getIndex() const
{
    return this->index;
}

bool    location::getAutoIndex() const
{
    return this->AutoIndex;
}

int     location::getRedirectCode() const
{
    return this->redirect_code;
}

std::string     location::getRedirectUrl() const
{
    return this->redirect_url;
}

std::map<std::string, std::string> location::getCgiMap() const
{
    return this->cgi_map;
}

std::string     location::getUploadPath() const
{
    return this->upload_path;
}

bool            location::getUploadEnable() const
{
    return this->upload_enable;
}

size_t          location::getMaxBodySize() const
{
    return this->max_body_size;
}

std::map<int, std::string>    location::getErrorPages() const
{
    return this->error_pages;
}


//print location info (for debugging)
void    location::printInfo() const
{
    if(this->path.empty())
        std::cout << "Location Path: /" << std::endl;
    else
        std::cout << "Location Path: " << this->path << std::endl;
    std::cout << "Methods: ";
    std::vector<std::string> tmp = getMethods();
    for (std::vector<std::string>::const_iterator it = tmp.begin(); it != tmp.end(); ++it)
    {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    if(this->root.empty())
        std::cout << "Root: Not Set" << std::endl;
    else    
        std::cout << "Root: " << this->root << std::endl;
    if(this->index.empty())
        std::cout << "Index: Not Set" << std::endl;
    else
        std::cout << "Index: " << this->index << std::endl;
    std::cout << "AutoIndex: " << (this->AutoIndex ? "on" : "off") << std::endl;
    if (this->redirect_code != 0)
        std::cout << "Redirect: " << this->redirect_code << " " << this->redirect_url << std::endl;
    std::cout << "CGI Map: " << std::endl;
    for (std::map<std::string, std::string>::const_iterator it = this->cgi_map.begin(); it != this->cgi_map.end(); ++it)
    {
        std::cout << "  " << it->first << " -> " << it->second << std::endl;
    }
    std::cout << "Upload Path: " << this->upload_path << std::endl;
    std::cout << "Upload Enable: " << (this->upload_enable ? "yes" : "no") << std::endl;
    std::cout << "Max Body Size: " << this->max_body_size << std::endl;
    std::cout << "Error Pages: " << std::endl;
    for (std::map<int, std::string>::const_iterator it = this->error_pages.begin(); it != this->error_pages.end(); ++it)
    {
        std::cout << "  " << it->first << " -> " << it->second << std::endl;
    }
}