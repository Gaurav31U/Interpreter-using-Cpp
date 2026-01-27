#include "scanner.h"
#include <iostream>
#include "utils.h"

namespace clox {
    
    scanner_t::scanner_t (const std::string& source)
      : m_source (source)
      , m_end (source.length())
    {
    }

    tokenlist_t scanner_t::scanTokens() {
        // std::cout << "Scanning Tokens..." << std::endl;
        while (!isAtEnd()) {
            // We are at the beginning of the next lexeme
            m_start = m_current;
            scanToken();
        }
        m_tokens.emplace_back (token_t {token_type_e::EOF_TOKEN, "", "null", m_line});
        return m_tokens;
    }

    error_code_t scanner_t::getLastError (void)
    {
        return m_last_error;
    }

    void scanner_t::scanToken() {
        char c = advance();
        // std::cout << "Scanning Token " << c << std::endl;
        switch (c) {
            case '(': addToken (token_type_e::LEFT_PAREN, "null"); break;
            case ')': addToken (token_type_e::RIGHT_PAREN, "null"); break;
            case '{': addToken (token_type_e::LEFT_BRACE, "null"); break;
            case '}': addToken (token_type_e::RIGHT_BRACE, "null"); break;
            case ',': addToken (token_type_e::COMMA, "null"); break;
            case '.': addToken (token_type_e::DOT, "null"); break;
            case '-': addToken (token_type_e::MINUS, "null"); break;
            case '+': addToken (token_type_e::PLUS, "null"); break;
            case ';': addToken (token_type_e::SEMICOLON, "null"); break;
            case '*': addToken (token_type_e::STAR, "null"); break;
            case '!':
                addToken(match('=') ? token_type_e::BANG_EQUAL : token_type_e::BANG, "null");
                break;
            case '=':
                addToken(match('=') ? token_type_e::EQUAL_EQUAL : token_type_e::EQUAL, "null");
                break;
            case '<':
                addToken(match('=') ? token_type_e::LESS_EQUAL : token_type_e::LESS, "null");
                break;
            case '>':
                addToken(match('=') ? token_type_e::GREATER_EQUAL : token_type_e::GREATER, "null");
                break;
            case '/':
                if (match('/')) {
                    // A comment goes until the end of the line.
                    while (peek() != '\n' && !isAtEnd()) advance();
                } else {
                    addToken(token_type_e::SLASH, "null");
                }
                break;
            case '"': 
                scan_string();
                break;
            case ' ':
            case '\r':
            case '\t':
                // Ignore whitespace.
                break;
            case '\n':
                m_line++;
                break;
            default:
                if (isDigit(c)) {
                    scan_number();
                } else if (isAlpha(c)) {
                    scan_identifier();
                } else {
                    std::string errline = "Unexpected character: " + std::string{c};
                    error (m_line, errline);
                    m_last_error = error_code_t::COMPILE_ERROR;
                }
                break;
        }
    }

    char scanner_t::advance() {
        return m_source[m_current++];
    }

    bool scanner_t::match (char expected) {
        if (isAtEnd()) return false;
        if (m_source[m_current] != expected) return false;

        m_current++;
        return true;
    }

    char scanner_t::peek() {
        if (isAtEnd()) return '\0';
        return m_source[m_current];
    }

    char scanner_t::peekNext() {
        if (m_current + 1 >= m_source.length()) return '\0';
        return m_source[m_current + 1];
    }

    bool scanner_t::isAtEnd() {
        return m_current >= m_end;
    }

    bool scanner_t::isDigit (char c) {
        return c >= '0' && c <= '9';
    }

    bool scanner_t::isAlpha (char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
    }

    bool scanner_t::isAlphaNumeric (char c) {
        return isAlpha(c) || isDigit(c);
    }

    void scanner_t::addToken (token_type_e type, std::string literal) {
        std::string t_text = m_source.substr (m_start, m_current-m_start);
        // std::cout << "Adding Token [" << t_text << "]." << std::endl;
        m_tokens.emplace_back (token_t {type, t_text, literal, m_line});
    }

    void scanner_t::scan_string() {
        while (peek() != '"' && !isAtEnd()) {
            if (peek() == '\n') m_line++;
            advance();
        }
        if (isAtEnd()) {
            error (m_line, "Unterminated string.");
            m_last_error = error_code_t::COMPILE_ERROR;
            return;
        }
        // The closing ".
        advance();
        // Trim the surrounding quotes.
        std::string value = m_source.substr (m_start+1, ((m_current-1) - (m_start+1)));
        addToken(token_type_e::STRING_TOKEN, value);
    }

    void scanner_t::scan_number() {
        bool isfloat = true;
        while (isDigit(peek())) advance();

        // Look for a fractional part.
        if (peek() == '.' && isDigit(peekNext())) {
          // Consume the "."
          advance();
          isfloat = true;
    
          while (isDigit(peek())) advance();
        }
        
        std::string number_as_string = m_source.substr (m_start, m_current-m_start);
        double number_as_double = atof (number_as_string.c_str());
        std::string double_as_string = std::to_string (number_as_double);
        double_as_string.erase ( double_as_string.find_last_not_of('0') + 1, std::string::npos );
        if (isfloat) {
            if (double_as_string.back() == '.') {
                double_as_string += "0";
            }
        }
        else {
            if (double_as_string.back() == '.') {
                double_as_string.erase ( double_as_string.find_last_not_of('.') + 1, std::string::npos );
            }
        }
        addToken(token_type_e::NUMBER, double_as_string);
    }

    void scanner_t::scan_identifier (void) {
        while (isAlphaNumeric(peek())) advance();
        std::string ident_text = m_source.substr(m_start, m_current-m_start);
        token_type_e ident_type;
        if (ident_text == "and") addToken (token_type_e::AND_TOKEN, "null");
        else if (ident_text == "class") addToken (token_type_e::CLASS_TOKEN, "null");
        else if (ident_text == "else") addToken (token_type_e::ELSE_TOKEN, "null");
        else if (ident_text == "false") addToken (token_type_e::FALSE_TOKEN, "null");
        else if (ident_text == "for") addToken (token_type_e::FOR_TOKEN, "null");
        else if (ident_text == "fun") addToken (token_type_e::FUN, "null");
        else if (ident_text == "if") addToken (token_type_e::IF_TOKEN, "null");
        else if (ident_text == "nil") addToken (token_type_e::NIL_TOKEN, "null");
        else if (ident_text == "or") addToken (token_type_e::OR_TOKEN, "null");
        else if (ident_text == "print") addToken (token_type_e::PRINT_TOKEN, "null");
        else if (ident_text == "return") addToken (token_type_e::RETURN_TOKEN, "null");
        else if (ident_text == "super") addToken (token_type_e::SUPER_TOKEN, "null");
        else if (ident_text == "this") addToken (token_type_e::THIS_TOKEN, "null");
        else if (ident_text == "true") addToken (token_type_e::TRUE_TOKEN, "null");
        else if (ident_text == "var") addToken (token_type_e::VAR_TOKEN, "null");
        else if (ident_text == "while") addToken (token_type_e::WHILE_TOKEN, "null");
        else addToken (token_type_e::IDENTIFIER, "null");
    }

} // namespace clox
