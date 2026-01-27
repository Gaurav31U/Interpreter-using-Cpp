#pragma once

#include <iostream>
#include "exception.h"

namespace clox {

    inline void error (std::size_t line, const std::string& logline) {
        std::cerr << "[line " << line << "] Error: " << logline << std::endl;
    }

    inline std::string parse_error (token_t token, const std::string& message) {
        if (token.m_type == token_type_e::EOF_TOKEN) {
            return ("[line " + std::to_string(token.m_line) + "] Error at end: " + message);
        }
        else {
            return ("[line " + std::to_string(token.m_line) + "] Error at '" + token.m_lexeme + "': " + message);
        }
    }

    inline void runtime_error (const RuntimeError& e) {
        std::cerr << e.m_message << "\n[line " << e.m_token.m_line << "]" << std::endl;
    }

    inline std::string stuff_double_in_string (double value) {
        std::string double_as_string = std::to_string(value);
        // std::cout << "parsing number1 [" << double_as_string << "]" << std::endl;
        double_as_string.erase ( double_as_string.find_last_not_of('0') + 1, std::string::npos );
        // std::cout << "parsing number2 [" << double_as_string << "]" << std::endl;
        if (double_as_string.back() == '.') {
            double_as_string.erase ( double_as_string.find_last_not_of('.') + 1, std::string::npos );
        }
        // std::cout << "parsing number3 [" << double_as_string << "]" << std::endl;
        return double_as_string;
}
} // namespace clox

