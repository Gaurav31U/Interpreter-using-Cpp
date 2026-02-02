#pragma once

#include "expr.h"
#include "../token.h"

namespace clox
{

class assign_t : public expr_t
{
public:
assign_t (token_t keywrd, token_t method)
      : m_keyword (keywrd)
      , m_method (method)
    {}
    ~assign_t() = default;
    virtual void accept (expr_t::visitor_t* visitor) override { return visitor->visitSuperExpr (*this);}
private:
    token_t m_keyword;
    token_t m_method;
};

} // namespace clox
