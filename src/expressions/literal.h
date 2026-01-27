#pragma once

#include "expr.h"
#include <string>
#include <iostream>

namespace clox
{

class literal_t : public expr_t
{
public:
    literal_t (std::string value, expr_t_e type)
        : expr_t (type)
        , m_value (value)
    {}
    ~literal_t() = default;
    virtual void accept (expr_t::visitor_t* visitor) override { return visitor->visitLiteralExpr (*this);}
public:
    std::string m_value;
};

} // namespace clox
