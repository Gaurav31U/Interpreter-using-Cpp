#pragma once

#include "expr.h"
#include "../token.h"

namespace clox
{

class super_t : public expr_t
{
public:
super_t (token_t keywrd, token_t method)
      : m_keyword (keywrd)
      , m_method (method)
    {
        m_expr_type = expr_t_e::IS_CALLABLE;
    }
    ~super_t() = default;
    virtual void accept (expr_t::visitor_t* visitor) override { return visitor->visitSuperExpr (*this);}
public:
    token_t m_keyword;
    token_t m_method;
};

} // namespace clox
