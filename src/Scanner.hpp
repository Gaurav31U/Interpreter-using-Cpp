#pragma once

#include <string>
#include <list>
#include "Tokens.hpp"

class Scanner {
public:
    Scanner(const std::string& source);
    ~Scanner();

    std::list<Token> scanTokens();

private:
    std::string _source;
    int _current = 0;
    int _start = 0;
    int _line = 1;
    std::list<Token> _tokens;

    bool isAtEnd();
    char advance();
    void addToken(TokenType type);
    void addToken(TokenType type, Literal literal);
    void scanToken();
    bool match(char expected);
    char peek();
    char peekNext();
    void parseString();
    void parseNumber();
    void parseIdentifier();
};