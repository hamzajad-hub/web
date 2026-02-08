#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>

#include "server.hpp"
#include "location.hpp"

class location;
class server;

class config
{
private:
    std::string                 config_path;
    std::ifstream               config_file;
    std::vector<std::string>    tokens;
    size_t                      token_index;
    std::vector<server>         servers;

public:
    config(const std::string &path);
    ~config();


    //Tokenizer
    void tokenizeConfigFile();
    static bool isSymbol(char c);
    bool pathExistsAndIsFile(const std::string &path);
    //Token utilities
    std::string peek() const;
    std::string get();
    std::string expect(const std::string &expected);

    // Helpers
    std::string joinRestUntilSemicolon(const std::vector<std::string>& tks, size_t& i);
    int toInt(const std::string &s);

    // Parsers
    location parseLocationBlock();
    void parseServerBlock();
    void parseTokens();

    // Getters
    const std::vector<server>& getServers() const { return servers; }


    void printTokens() const;
    void printServersVector() const;
};




#endif
