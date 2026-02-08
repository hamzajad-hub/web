#include "../includes/response.hpp"

Response::Response()
{
    
}

Response::~Response() {}

std::string Response::getHeader(const std::string &key) const
{
    std::map<std::string, std::string>::const_iterator it = headers.find(key);
    if (it != headers.end())
        return it->second;
    return "";
}


int check_method(location loc, std::string method)
{
    std::vector<std::string> methods = loc.getMethods();
    for(size_t i = 0 ; i < methods.size(); i++)
    {
        if(!method.compare(methods[i]))
            return (1);
    }
    return(0);
}

bool is_directory(const std::string &path)
{
    struct stat s;
    if(stat(path.c_str(),&s) == 0)
        return(S_ISDIR(s.st_mode));
    return false;
}

bool FileExist(const std::string &path)
{
    struct stat s;
    return(stat(path.c_str(),&s) == 0);
}

void remplire_body(const std::string &path, std::string &body)
{
    std::ifstream file(path.c_str());
    if(!file)
    {
        body = "Error opening file";;
        return ;
    }
    std::string line;
    body.clear();
    while(std::getline(file, line))
    {
        body += line + "\n";
    }
    file.close();
}

std::string getMimetype(const std::string &path)
{
    size_t dot_pos = path.find_last_of('.');
    if(dot_pos == std::string::npos)
        return "text/plain";
    std::string extension = path.substr(dot_pos + 1);
    if(extension == "html" || extension == "htm")
        return "text/html";
    else if(extension == "css")
        return "text/css";
    else if(extension == "js")
        return "application/javascript";
    else if(extension == "jpg" || extension == "jpeg")
        return "image/jpeg";
    else if(extension == "png")
        return "image/png";
    else if(extension == "gif")
        return "image/gif";
    else if(extension == "txt")
        return "text/plain";
    else
        return "application/octet-stream";
}

std::string generate_autoindex_html(const std::string &path)
{
    std::string html = "<html><head><title>Index of " + path + "</title></head><body>";
    html += "<h1>Index of " + path + "</h1><ul>";

    DIR *dir = opendir(path.c_str());
    if (dir == NULL)
    {
        html += "<li>Error opening directory</li>";
        html += "</ul></body></html>";
        return html;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL)
    {
        std::string name = entry->d_name;
        if (name != "." && name != "..")
        {
            html += "<li><a href=\"" + name + "\">" + name + "</a></li>";
        }
    }
    closedir(dir);

    html += "</ul></body></html>";
    return html;
}

void Response::MethodGET(location loc, server serv, request_t *req)
{
    (void)serv;
    std::string path;
    if(req->uri == "/")
        path = loc.getRoot() + "/" + loc.getIndex();
    else
    {
        path = loc.getRoot() + "/" + req->uri.substr(loc.getPath().length());
    }

    //verifie si c'est fichier ou dossier
    if(is_directory(path))
    {
        std::string path_index = path + "/" + loc.getIndex();
        if(FileExist(path_index))
        {
            this->status_code = 200;
            this->status_message = "OK";
            remplire_body(path_index, this->body);
            std::stringstream ss;
            ss << this->body.size();
            this->headers["Content-Length"] = ss.str();
            this->headers["Content-Type"] = getMimetype(path_index);
            return ;

        }
        else
        {
            if(loc.getAutoIndex())
            {
                this->body = generate_autoindex_html(path);
                this->status_code = 200;
                this->status_message = "OK";
                headers["Content-Type"] = "text/html";
                std::stringstream ss;
                ss << this->body.size();
                headers["Content-Length"] = ss.str();
                return;
            }
            else
            {
                this->status_code = 403;;
                this->status_message = "Forbidden";
                return ;
            }
        }
    }
    else
    {
        std::cout<<"PATH :::" <<path<<std::endl;
        if(FileExist(path))
        {
            this->status_code = 200;
            this->status_message = "OK";
            remplire_body(path, this->body);
            std::stringstream ss;
            ss << this->body.size();
            this->headers["Content-Length"] = ss.str();
            this->headers["Content-Type"] = getMimetype(path);
            return ;
        }
        else
        {
            
            this->status_code = 404;
            this->status_message = "Not Foundsss";
            return ;
        }
    }
}


void Response::MethodPost(location loc, server serv, request_t *req)
{
    (void)serv;

    if (!loc.getUploadEnable())
    {
        this->status_code = 403;
        this->status_message = "Forbidden";
        return ;
    }

    if (req->body.size() > loc.getMaxBodySize())
    {
        this->status_code = 413;
        this->status_message = "Payload Too Largeeee";
        return ;
    }

    std::string path = loc.getUploadPath();
    std::cout << "POST method upload path : " << path <<std::endl;
    std::string final_path;
    if (is_directory(path))
    {
        std::time_t t = std::time(NULL);
        std::stringstream ss;
        ss << t;
        final_path = path + "/upload_" + ss.str();
    }
    else if (FileExist(path))
    {

        // fichier → utiliser ce fichier
        final_path = path;
    }
    else
    {
        // ni fichier ni dossier → invalide
        this->status_code = 500;
        this->status_message = "Internal Server Error";
        return ;
    }

    // Écriture du body dans le fichier
    std::ofstream out(final_path.c_str(), std::ios::binary);

    if (!out.is_open())
    {
        std::cout << "Failed to open file for writing: " << final_path << std::endl;
        this->status_code = 500;
        this->status_message = "Internal Server Error";
        return ;
    }

    out.write(req->body.data(), req->body.size());
    out.close();

    // Success
    this->status_code = 201;
    this->status_message = "Created";
    this->body = "File uploaded successfully to " + final_path;
}

void Response::error_page(const server& serv)
{
    const std::map<int, std::string>& error_pages = serv.getErrorPages();

    std::map<int, std::string>::const_iterator it = error_pages.find(this->status_code);

    if (it != error_pages.end())
    {
        std::string content;
        remplire_body(it->second, content);
        this->body = content;
        return;
    }

}

void Response::setsession_id(std::string s_id)
{
    this->session_id = s_id;
}

std::string Response::getsession_id()const
{
    return this->session_id;
}

std::string generateSessionId()
{
    std::stringstream ss;
    ss << "SID_" << time(NULL) << rand();
    return ss.str();
}


void Response::handle_req(location loc, server serv, request_t *req)
{

    bool methode_check;
    (void)methode_check;
    (void)serv;

    this->http_version = req->http_version;

    if (session_id.empty())
    {
        session_id = generateSessionId();

        Session s;
        s.id = session_id;
        s.last_access = time(NULL);
       
        addSession(session_id, s);
        this->headers["Set-Cookie"] =
            "session_id=" + session_id;
    }
    else
    {
        getSession(session_id).last_access = time(NULL);
    }


    if (req->headers.count("Host"))
        this->headers["Host"] = req->headers.at("Host");
    else
        this->headers["Host"] = "";

    if (req->headers.count("User-Agent"))
        this->headers["User-Agent"] = req->headers.at("User-Agent");
    else
        this->headers["User-Agent"] = "";

    //check methods
    if(check_method(loc, req->method))
        methode_check = true;
    else
    methode_check = false;
    //if method not allowed
    if(!methode_check)
    {
        this->status_code = 405;
        this->status_message = "Method Not Allowed";
        return ;
    }
    //redirection
    if(loc.getRedirectCode() != 0)
    {
        this->status_code = loc.getRedirectCode();
        this->headers["Location"] = loc.getRedirectUrl();
        this->body = "HELLO IN REDIRECTION";
        return ;
    }
    //max body size
    if(req->body.size() > loc.getMaxBodySize())
    {
        this->status_code = 413;
        this->body = "413 Payload Too Largessss";
        return ;
    }
    //method delete
    if(req->method == "DELETE")
    {
        int res = deletePath(loc.getRoot() + req->uri.substr(loc.getPath().length()));
        if(res == 200)
        {
            this->status_code = 200;
            this->status_message = "OK";
            this->body = "Resource deleted successfully";
        }
        else if(res == 404)
        {
            this->status_code = 404;
            this->status_message = "Not Founddddd";
            this->body = "Resource not found";
        }
        else if(res == 403)
        {
            this->status_code = 403;
            this->status_message = "Forbidden";
            this->body = "Permission denied to delete the resource";
        }
        return ;
    }
    // CGI handling
    if(loc.getCgiMap().size() > 0)
    {
        std::string uri = "/" + req->uri;
        size_t dot_pos = uri.find_last_of('.');

        if(dot_pos != std::string::npos)
        {
            std::string extension = uri.substr(dot_pos);   // ex: "py", "php"
            std::map<std::string, std::string> cgi_map = loc.getCgiMap();

            std::map<std::string, std::string>::iterator it = cgi_map.find(extension);
            if(it != cgi_map.end())
            {
                std::string interpreter = it->second;
                std::string script = loc.getRoot() + uri.substr(loc.getPath().length()); // /www/cgi/test.py
                // Création du handler CGI
                CgiHandler cgi(script, req->method, extension, req->body, req->headers);
                cgi.handleRequest();
                
                this->body = cgi.getResponseBody();
                this->status_code = cgi.getStatusCode();
                if (this->status_code == 200)
                    this->status_message = "OK";
                else if (this->status_code == 408)
                    this->status_message = "Request Timeout";
                else if (this->status_code == 500)
                    this->status_message = "Internal Server Error";

                return;
            }
        }
    }
    if(req->method == "GET")
    {
        MethodGET(loc, serv, req);
    }
    if (req->method =="POST")
    {
        MethodPost(loc, serv, req);
    }
    error_page(serv);
}


int Response::deletePath(const std::string &path)
{
    struct stat info;

    if (lstat(path.c_str(), &info) < 0)
    {
        if (errno == ENOENT)
            return 404;
        return 500;
    }

    if (S_ISLNK(info.st_mode))
    {
        if (unlink(path.c_str()) < 0)
            return 403;
        return 200;
    }

    if (S_ISREG(info.st_mode))
    {
        if (unlink(path.c_str()) < 0)
            return 403;
        return 200;
    }

    if (S_ISDIR(info.st_mode))
    {
        DIR *dir = opendir(path.c_str());
        if (!dir)
            return 403;

        struct dirent *entry;
        while ((entry = readdir(dir)))
        {
            std::string name = entry->d_name;

            if (name == "." || name == "..")
                continue;

            std::string childPath = path + "/" + name;

            int res = deletePath(childPath);
            if (res != 200)
            {
                closedir(dir);
                return res;
            }
        }
        closedir(dir);

        if (rmdir(path.c_str()) < 0)
            return 403;
        return 200;
    }

    return 403;
}


std::string Response::getRawResponse() const
{
    std::ostringstream oss;
    oss << this->http_version << " " << this->status_code << " " << this->status_message << "\r\n";
    for (std::map<std::string, std::string>::const_iterator it = this->headers.begin(); it != this->headers.end(); ++it)
    {
        oss << it->first << ": " << it->second << "\r\n";
    }
    oss << "\r\n";
    oss << this->body;
    return oss.str();
}

void Response::printResponse() const
{
    std::cout << this->http_version << " " << this->status_code << " " << this->status_message << "\n";
    for (std::map<std::string, std::string>::const_iterator it = this->headers.begin(); it != this->headers.end(); ++it)
    {
        std::cout << it->first << ": " << it->second << "\n";
    }
    std::cout << "\n";
    std::cout<<"Body: "<<std::endl;
    std::cout << this->body << "\n";
}