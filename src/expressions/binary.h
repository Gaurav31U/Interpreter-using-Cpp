#pragma once

#include "expr.h"
#include "../token.h"

namespace clox
{

class binary_t : public expr_t
{
public:
    binary_t (expr_t_ptr left, token_t opname, expr_t_ptr right, expr_t_e type)
      : expr_t (type)
      , m_left (left)
      , m_operator (opname)
      , m_right (right)
    {}
    ~binary_t() = default;
    virtual void accept (expr_t::visitor_t* visitor) override { return visitor->visitBinaryExpr (*this);}
public:
    expr_t_ptr m_left;
    token_t m_operator;
    expr_t_ptr m_right;
};

} // namespace clox
