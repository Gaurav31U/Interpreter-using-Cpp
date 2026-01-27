#pragma once

#include "stmt.h"
#include "expr.h"
#include "../token.h"

namespace clox
{

class return_stmt_t : public stmt_t
{
public:
    return_stmt_t (token_t keyword, expr_t_ptr value)
        : m_keyword (keyword)
        , m_value (value)
    {}
    ~return_stmt_t() = default;
    virtual void accept (stmt_t::visitor_t* visitor) override { return visitor->visitReturnStmt (*this);}
public:
    token_t m_keyword;
    expr_t_ptr m_value;
};

} // namespace clox
