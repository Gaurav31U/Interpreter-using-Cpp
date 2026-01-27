#pragma once

#include "stmt.h"
#include "expr.h"

namespace clox
{

class expr_stmt_t : public stmt_t
{
public:
    expr_stmt_t (expr_t_ptr expr)
        : m_expr (expr)
    {}
    ~expr_stmt_t() = default;
    virtual void accept (stmt_t::visitor_t* visitor) override { return visitor->visitExpressionStmt (*this);}
public:
    expr_t_ptr m_expr;
};

} // namespace clox
