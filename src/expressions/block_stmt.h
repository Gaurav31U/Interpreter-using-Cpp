#pragma once

#include "stmt.h"
#include "expr.h"
#include <vector>

namespace clox
{

class block_stmt_t : public stmt_t
{
public:
    block_stmt_t (std::vector<stmt_t_ptr> statements)
        : m_statements (statements)
    {}
    ~block_stmt_t() = default;
    virtual void accept (stmt_t::visitor_t* visitor) override { return visitor->visitBlockStmt (*this);}
public:
    std::vector<stmt_t_ptr> m_statements;
};

} // namespace clox

