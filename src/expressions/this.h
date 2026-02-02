#pragma once

#include "expr.h"
#include "../token.h"

namespace clox
{

class this_t : public expr_t
{
public:
    this_t (token_t keywrd)
      : m_keyword (keywrd)
    {}
    ~this_t() = default;
    virtual void accept (expr_t::visitor_t* visitor) override { return visitor->visitThisExpr (*this);}
private:
    token_t m_keyword;
};

} // namespace clox
