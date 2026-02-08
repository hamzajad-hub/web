#include "../includes/config.hpp"


void config::printTokens() const
{
    std::cout << "Tokens:" << std::endl;
    for (size_t i = 0; i < tokens.size(); ++i)
    {
        std::cout << i << ": " << tokens[i] << std::endl;
    }
}

void config::printServersVector() const
{
    std::cout << "Parsed Servers:" << std::endl;
    for (size_t i = 0; i < servers.size(); ++i)
    {
        std::cout << "Server " << i + 1 << ":" << std::endl;
        servers[i].printInfo();
        std::cout << "------------------------" << std::endl;
    }
}


bool config::pathExistsAndIsFile(const std::string &path) {
    struct stat s;
    if (stat(path.c_str(), &s) != 0) {
        // fichier inexistant
        return false;
    }
    return S_ISREG(s.st_mode); // true si c'est un fichier régulier
}

config::config(const std::string &path)
    : config_path(path), token_index(0)
{
    if (!pathExistsAndIsFile(config_path))
        throw std::runtime_error("Config file does not exist or is not a regular file: " + config_path);

    config_file.open(config_path.c_str());
    if (!config_file.is_open())
        throw std::runtime_error("Could not open config file: " + config_path);

    tokenizeConfigFile();
    parseTokens();
}

config::~config() {}


bool config::isSymbol(char c)
{
    return (c == '{' || c == '}' || c == ';');
}

void config::tokenizeConfigFile()
{
    std::string line;

    while (std::getline(config_file, line))
    {
        size_t comment = line.find('#');
        if (comment != std::string::npos)
            line.erase(comment);

        for (size_t i = 0; i < line.size(); ++i)
        {
            if (std::isspace(line[i]))
                continue;

            if (isSymbol(line[i]))
            {
                tokens.push_back(std::string(1, line[i]));
            }
            else
            {
                size_t start = i;
                while (i < line.size() && !std::isspace(line[i]) && !isSymbol(line[i]))
                    i++;
                tokens.push_back(line.substr(start, i - start));
                i--;
            }
        }
    }
}

std::string config::peek() const
{
    if (token_index >= tokens.size())
        return "";
    return tokens[token_index];
}

std::string config::get()
{
    if (token_index >= tokens.size())
        throw std::runtime_error("Unexpected end of tokens");
    return tokens[token_index++];
}

std::string config::expect(const std::string &expected)
{
    std::string t = get();
    if (t != expected)
        throw std::runtime_error("Expected '" + expected + "' but got '" + t + "'");
    return t;
}

std::string config::joinRestUntilSemicolon(const std::vector<std::string>& tks, size_t& i)
{
    std::string out;
    while (i < tks.size() && tks[i] != ";")
    {
        if (!out.empty()) out += " ";
        out += tks[i++];
    }
    if (i >= tks.size() || tks[i] != ";")
        throw std::runtime_error("Missing semicolon ';'");
    i++;
    return out;
}

int config::toInt(const std::string &s)
{
    if (s.empty())
        throw std::runtime_error("Empty number");

    for (size_t i = 0; i < s.size(); i++)
    {
        if (!std::isdigit(s[i]))
            throw std::runtime_error("Not a number: " + s);
    }

    long v = std::atol(s.c_str());

    if (v < 1 || v > 65535)
        throw std::runtime_error("Port out of range: " + s);

    return static_cast<int>(v);
}


location config::parseLocationBlock()
{
    location loc;

    std::string path = get();
    loc.setPath(path);

    expect("{");

    while (peek() != "}")
    {
        std::string key = get();

        if (key == "root")
        {
            size_t idx = token_index;
            std::string value = joinRestUntilSemicolon(tokens, idx);
            token_index = idx;
            loc.setRoot(value);
        }
        else if (key == "index")
        {
            size_t idx = token_index;
            std::string value = joinRestUntilSemicolon(tokens, idx);
            token_index = idx;
            loc.setIndex(value);
        }
        else if (key == "methods")
        {
            size_t idx = token_index;
            std::string list = joinRestUntilSemicolon(tokens, idx);
            token_index = idx;

            std::istringstream iss(list);
            std::string m;
            std::vector<std::string> vec;
            while (iss >> m)
                vec.push_back(m);
            loc.setMethods(vec);
        }
        else if (key == "autoindex")
        {
            size_t idx = token_index;
            std::string v = joinRestUntilSemicolon(tokens, idx);
            token_index = idx;
            loc.setAutoIndex(v == "on");
        }
        else if (key == "upload_path")
        {
            size_t idx = token_index;
            std::string v = joinRestUntilSemicolon(tokens, idx);
            token_index = idx;
            loc.setUploadPath(v);
            loc.setUploadEnable(true);
        }
        else if(key == "upload_enable")
        {
            size_t idx = token_index;
            std::string v = joinRestUntilSemicolon(tokens, idx);
            token_index = idx;
            loc.setUploadEnable(v == "on");
        }
        else if (key == "max_body_size")
        {
            size_t idx = token_index;
            std::string v = joinRestUntilSemicolon(tokens, idx);
            token_index = idx;

            long long tmp;
            std::istringstream iss(v);

            if (!(iss >> tmp) || tmp < 0)
            {
                throw std::runtime_error("Invalid max_body_size");
            }

            loc.setMaxBodySize(static_cast<size_t>(tmp));
        }
        else if (key == "cgi")
        {
            std::string ext = get();
            std::string cgi_path = get();
            expect(";");
            std::map<std::string, std::string> cgi_map = loc.getCgiMap();
            cgi_map[ext] = cgi_path;
            loc.setCGIMap(cgi_map);
        }
        else if (key == "error_page")
        {
            size_t idx = token_index;
            std::string value = joinRestUntilSemicolon(tokens, idx);
            token_index = idx;

            std::istringstream iss(value);
            std::string codeStr, pathFile;
            iss >> codeStr >> pathFile;

            loc.setErrorPage(toInt(codeStr), pathFile);
        }
        else if(key == "redirect")
        {
            size_t idx = token_index;
            std::string value = joinRestUntilSemicolon(tokens, idx);
            token_index = idx;

            std::istringstream iss(value);
            std::string codeStr, url;
            iss >> codeStr >> url;

            loc.setRedirect(toInt(codeStr), url);
        }
        else
        {
            // skip unknown directives in yellow color
            std::cout << "\033[33mSkipping unknown directive in location: " << key << "\033[0m" << std::endl;
            throw std::runtime_error("Unknown directive in location: " + key);
            size_t idx = token_index;
            joinRestUntilSemicolon(tokens, idx);
            token_index = idx;
        }
    }

    expect("}");
    return loc;
}

void check_host(const std::string &host)
{
    if (host != "localhost")
    {
        std::istringstream iss(host);
        std::string segment;
        int dots = 0;

        while (std::getline(iss, segment, '.'))
        {
            if (segment.empty() || segment.size() > 3)
                throw std::runtime_error("Invalid host: " + host);
            for (size_t i = 0; i < segment.size(); ++i)
            {
                if (!std::isdigit(segment[i]))
                    throw std::runtime_error("Invalid host: " + host);
            }
            int num = std::atoi(segment.c_str());
            if (num < 0 || num > 255)
                throw std::runtime_error("Invalid host: " + host);
            dots++;
        }
        if (dots != 4)
            throw std::runtime_error("Invalid host: " + host);
    }
}

void config::parseServerBlock()
{
    expect("server");
    expect("{");

    server srv;

    while (peek() != "}")
    {
        std::string key = get();

        if (key == "listen")
        {
            std::string host_port = get();
            size_t colon_pos = host_port.find(':');
            if (colon_pos == std::string::npos)
                throw std::runtime_error("Invalid listen directive: " + host_port);

            std::string host = host_port.substr(0, colon_pos);
            std::string port_str = host_port.substr(colon_pos + 1);

            int port = toInt(port_str);
            
            srv.addHostPort(host, port);
            expect(";");
        }

        else if (key == "server_name")
        {
            std::string name = get();
            expect(";");
            srv.setServerNames(name);
        }
        else if (key == "root")
        {
            size_t idx = token_index;
            std::string value = joinRestUntilSemicolon(tokens, idx);
            token_index = idx;
            srv.setRootDefault(value);
        }
        else if (key == "index")
        {
            size_t idx = token_index;
            std::string value = joinRestUntilSemicolon(tokens, idx);
            token_index = idx;
            srv.setIndexDefault(value);
        }
        else if (key == "error_page")
        {
            size_t idx = token_index;
            std::string value = joinRestUntilSemicolon(tokens, idx);
            token_index = idx;

            std::istringstream iss(value);
            std::string codeStr, path;
            iss >> codeStr >> path;

            srv.setErrorPage(toInt(codeStr), path);
        }
        else if (key == "max_body_size")
        {
            size_t idx = token_index;
            std::string value = joinRestUntilSemicolon(tokens, idx);
            token_index = idx;

            size_t size = 0;
            std::istringstream iss(value);
            iss >> size;

            srv.setMaxBodySize(size);
        }
        else if (key == "autoindex")
        {
            size_t idx = token_index;
            std::string value = joinRestUntilSemicolon(tokens, idx);
            token_index = idx;

            srv.setAutoindexDefault(value == "on");
        }
        else if (key == "location")
        {
            location loc = parseLocationBlock();
            srv.addLocation(loc);
        }
        else
        {
            std::cout << "\033[31mSkipping unknown directive: " << key << "\033[0m" << std::endl;
            throw std::runtime_error("Unknown directive in server: " + key);
            
            size_t idx = token_index;
            joinRestUntilSemicolon(tokens, idx);
            token_index = idx;
        }
    }

    expect("}");
    servers.push_back(srv);
}

void config::parseTokens()
{
    while (token_index < tokens.size())
    {
        if (peek() == "server")
            parseServerBlock();
        else
            get(); // skip token
    }
}
