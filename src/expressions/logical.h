#pragma once

#include "expr.h"
#include "../token.h"

namespace clox
{

class logical_t : public expr_t
{
public:
    logical_t (expr_t_ptr left, token_t opname, expr_t_ptr right)
      : m_left (left)
      , m_operator (opname)
      , m_right (right)
    {}
    ~logical_t() = default;
    virtual void accept (expr_t::visitor_t* visitor) override { return visitor->visitLogicalExpr (*this);}
public:
    expr_t_ptr m_left;
    token_t m_operator;
    expr_t_ptr m_right;
};

} // namespace clox
