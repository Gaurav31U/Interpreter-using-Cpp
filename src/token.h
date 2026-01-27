#pragma once

#include <string>

#include "definitions.h"

namespace clox {

class token_t
{
public:
    token_t (token_type_e type, const std::string& lexeme, const std::string& literal, std::size_t line);

    std::string toString (void) const;

public:
    token_type_e m_type;
    std::string m_lexeme;
    std::size_t m_line;
    std::string m_literal;
};

} // namespace clox
