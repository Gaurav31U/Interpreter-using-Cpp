#pragma once

#include <string>
#include <vector>

#include "token.h"

namespace clox {

using tokenlist_t = std::vector<token_t>;

class scanner_t
{
public:
    scanner_t (const std::string& source);
    tokenlist_t scanTokens (void);
    error_code_t getLastError (void);

private:
    void scanToken (void);
    char advance (void);
    bool match (char expected);
    char peek (void);
    char peekNext (void);
    bool isAtEnd (void);
    bool isDigit(char c);
    bool isAlpha(char c);
    bool isAlphaNumeric(char c);
    void addToken (token_type_e type, std::string literal);
    void scan_string (void);
    void scan_number (void);
    void scan_identifier (void);

private:
    std::string m_source;
    tokenlist_t m_tokens;
    std::size_t m_start = 0;
    std::size_t m_current = 0;
    std::size_t m_line = 1;
    std::size_t m_end;
    error_code_t m_last_error = error_code_t::OK;
};

} // namespace clox
