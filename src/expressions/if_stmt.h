#pragma once

#include "stmt.h"
#include "expr.h"
#include <vector>

namespace clox
{

class if_stmt_t : public stmt_t
{
public:
    if_stmt_t (expr_t_ptr condition, stmt_t_ptr then_branch, stmt_t_ptr else_branch)
        : m_condition (condition)
        , m_then_branch (then_branch)
        , m_else_branch (else_branch)
    {}
    ~if_stmt_t() = default;
    virtual void accept (stmt_t::visitor_t* visitor) override { return visitor->visitIfStmt (*this);}
public:
    expr_t_ptr m_condition;
    stmt_t_ptr m_then_branch;
    stmt_t_ptr m_else_branch;
};

} // namespace clox

