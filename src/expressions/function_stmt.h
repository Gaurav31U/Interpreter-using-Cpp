#pragma once

#include "stmt.h"
#include "expr.h"
#include <vector>
#include "../token.h"

namespace clox
{

class function_stmt_t : public stmt_t
{
public:
    function_stmt_t (token_t name, std::vector<token_t> params, std::vector<stmt_t_ptr> body)
        : m_name (name)
        , m_params (params)
        , m_body (body)
    {}
    ~function_stmt_t() = default;
    virtual void accept (stmt_t::visitor_t* visitor) override { return visitor->visitFunctionStmt (*this);}
public:
    token_t m_name;
    std::vector<token_t> m_params;
    std::vector<stmt_t_ptr> m_body;
};

using function_stmt_ptr = std::shared_ptr<function_stmt_t>;
} // namespace clox

