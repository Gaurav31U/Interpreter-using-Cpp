#pragma once

#include "expr.h"
#include "../token.h"
#include <vector>

namespace clox
{

class call_t : public expr_t
{
public:
call_t (expr_t_ptr callee, token_t paren, std::vector<expr_t_ptr> arguments)
      : m_callee (callee)
      , m_paren (paren)
      , m_arguments (arguments)
    {}
    ~call_t() = default;
    virtual void accept (expr_t::visitor_t* visitor) override { return visitor->visitCallExpr (*this);}
public:
    expr_t_ptr m_callee;
    token_t m_paren;
    std::vector<expr_t_ptr> m_arguments;
};

} // namespace clox
