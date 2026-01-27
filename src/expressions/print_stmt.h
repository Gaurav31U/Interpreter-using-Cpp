#pragma once

#include "stmt.h"
#include "expr.h"

namespace clox
{

class print_stmt_t : public stmt_t
{
public:
    print_stmt_t (expr_t_ptr expr)
        : m_expr (expr)
    {}
    ~print_stmt_t() = default;
    virtual void accept (stmt_t::visitor_t* visitor) override { return visitor->visitPrintStmt (*this);}
public:
    expr_t_ptr m_expr;
};

} // namespace clox
