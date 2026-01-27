#pragma once

#include "expr.h"
#include "../token.h"

namespace clox
{

class unary_t : public expr_t
{
public:
    unary_t (token_t opname, expr_t_ptr right)
      : expr_t (right->m_expr_type)
      , m_operator (opname)
      , m_right (right)
    {}
    ~unary_t() = default;
    virtual void accept (expr_t::visitor_t* visitor) override { return visitor->visitUnaryExpr (*this);}
public:
    token_t m_operator;
    expr_t_ptr m_right;
};

} // namespace clox
