#include "token.h"

namespace clox {
    
    token_t::token_t (token_type_e type, const std::string& lexeme, const std::string& literal, std::size_t line)
      : m_type (type)
      , m_lexeme (lexeme)
      , m_line (line)
      , m_literal (literal)
    {}

    std::string token_t::toString (void) const {
        std::string t_sep = " ";
        std::string stringrep = token_type_e_toString(m_type) + t_sep + m_lexeme + t_sep + m_literal;
        return (stringrep);
    }
    
} // namespace clox
