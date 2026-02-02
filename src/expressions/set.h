#pragma once

#include "expr.h"
#include "../token.h"

namespace clox
{

class set_t : public expr_t
{
public:
    set_t (expr_t_ptr object, token_t name, expr_t_ptr value)
        : m_object (object)
        , m_name (name)
        , m_value (value)
    {}
    ~set_t() = default;
    virtual void accept (expr_t::visitor_t* visitor) override { return visitor->visitSetExpr (*this);}
private:
    expr_t_ptr m_object;
    token_t m_name;
    expr_t_ptr m_value
};

} // namespace clox
