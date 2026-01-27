#pragma once

#include "expr.h"
#include "../token.h"

namespace clox
{

class variable_t : public expr_t
{
public:
    variable_t (token_t name)
      : m_name (name)
    {}
    ~variable_t() = default;
    virtual void accept (expr_t::visitor_t* visitor) override { return visitor->visitVariableExpr (*this);}
public:
    token_t m_name;
};

} // namespace clox
