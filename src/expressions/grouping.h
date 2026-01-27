#pragma once

#include "expr.h"

namespace clox
{

class grouping_t : public expr_t
{
public:
    grouping_t (expr_t_ptr expression)
      : expr_t (expression->m_expr_type)
      , m_expression (expression)
    {}
    ~grouping_t() = default;
    virtual void accept (expr_t::visitor_t* visitor) override { return visitor->visitGroupingExpr (*this);}
public:
    expr_t_ptr m_expression;
};

} // namespace clox
