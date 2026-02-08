/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   location.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asmae <asmae@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 14:18:47 by asmae             #+#    #+#             */
/*   Updated: 2025/12/08 16:04:44 by asmae            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LOCATION_HPP
#define LOCATION_HPP


#include"common.hpp"


class location
{
    private:
        std::string  path;
        std::vector<std::string> methods;
        std::string root;
        std::string index;
        bool    AutoIndex;
        int     redirect_code;
        std::string     redirect_url;
        std::map<std::string, std::string> cgi_map;
        std::string     upload_path;
        bool            upload_enable;
        size_t          max_body_size;
        std::map<int, std::string>    error_pages;

    public:
        location();
        ~location();
        
        //setters
        void    setPath(std::string path);
        void    setMethods(std::vector<std::string> methods);
        void    setRoot(std::string root);
        void    setIndex(std::string index);
        void    setAutoIndex(bool AutoIndex);
        void    setRedirect(int code, std::string url);
        void    setCGIMap(std::map<std::string, std::string> cgi_map);
        void    setUploadPath(std::string path);
        void    setUploadEnable(bool enable);
        void    setMaxBodySize(size_t size);
        void    setErrorPage(int code, std::string path);
        //getters
        std::string  getPath() const;
        std::vector<std::string> getMethods() const;
        std::string getRoot() const;
        std::string getIndex() const;
        bool    getAutoIndex() const;
        int     getRedirectCode() const;
        std::string     getRedirectUrl() const;
        std::map<std::string, std::string> getCgiMap() const;
        std::string     getUploadPath() const;
        bool            getUploadEnable() const;
        size_t          getMaxBodySize() const;
        std::map<int, std::string>    getErrorPages() const;


        //print location info (for debugging)
        void    printInfo() const;

 };
 
#endif