#pragma once

#include "stmt.h"
#include "function_stmt.h"
#include "expr.h"
#include "variable.h"
#include <vector>
#include "../token.h"

namespace clox
{

class class_stmt_t : public stmt_t
{
public:
    class_stmt_t (token_t name, std::shared_ptr<variable_t> superclass, std::vector<function_stmt_ptr> methods)
        : m_name (name)
        , m_methods (methods)
        , m_superclass (superclass)
    {}
    ~class_stmt_t() = default;
    virtual void accept (stmt_t::visitor_t* visitor) override { return visitor->visitClassStmt (*this);}
public:
    token_t m_name;
    std::vector<function_stmt_ptr> m_methods;
    std::shared_ptr<variable_t> m_superclass;
};

} // namespace clox

