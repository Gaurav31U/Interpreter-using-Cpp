#pragma once

#include "stmt.h"
#include "expr.h"
#include "../token.h"

namespace clox
{

class var_stmt_t : public stmt_t
{
public:
    var_stmt_t (token_t name, expr_t_ptr initializer)
        : m_name (name)
        , m_initializer (initializer)
    {}
    ~var_stmt_t() = default;
    virtual void accept (stmt_t::visitor_t* visitor) override { return visitor->visitVarStmt (*this);}
public:
    token_t m_name;
    expr_t_ptr m_initializer;
};

} // namespace clox
