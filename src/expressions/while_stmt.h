#pragma once

#include "stmt.h"
#include "expr.h"
#include <vector>

namespace clox
{

class while_stmt_t : public stmt_t
{
public:
    while_stmt_t (expr_t_ptr condition, stmt_t_ptr initializer)
        : m_condition (condition)
        , m_body (initializer)
    {}
    ~while_stmt_t() = default;
    virtual void accept (stmt_t::visitor_t* visitor) override { return visitor->visitWhileStmt (*this);}
public:
    expr_t_ptr m_condition;
    stmt_t_ptr m_body;
};

} // namespace clox

