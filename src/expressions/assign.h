#pragma once

#include "expr.h"
#include "../token.h"

namespace clox
{

class assign_t : public expr_t
{
public:
assign_t (token_t name, expr_t_ptr value)
      : m_name (name)
      , m_value (value)
    {}
    ~assign_t() = default;

    virtual void accept (expr_t::visitor_t* visitor) override { return visitor->visitAssignExpr (*this);}

public:
    token_t m_name;
    expr_t_ptr m_value;
};

} // namespace clox
