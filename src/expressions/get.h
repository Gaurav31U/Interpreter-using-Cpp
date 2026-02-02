#pragma once

#include "expr.h"
#include "../token.h"

namespace clox
{

class get_t : public expr_t
{
public:
    get_t (expr_t_ptr object, token_t name)
        : m_object (object)
        , m_name (name)
    {}
    ~get_t() = default;
    virtual void accept (expr_t::visitor_t* visitor) override { return visitor->visitGetExpr (*this);}
private:
    expr_t_ptr m_object;
    token_t m_name;
};

} // namespace clox
