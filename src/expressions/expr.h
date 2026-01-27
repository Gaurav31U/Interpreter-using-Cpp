#pragma once

#include <memory>
#include "visitor.h"
#include "../definitions.h"

namespace clox
{
class expr_t;
class assign_t;
class binary_t;
class call_t;
class get_t;
class grouping_t;
class literal_t;
class logical_t;
class set_t;
class super_t;
class this_t;
class unary_t;
class variable_t;
    

class expr_t
{
public:
    class visitor_t {
        public:
            virtual void visitBaseExpr (expr_t& expr) = 0;
            virtual void visitAssignExpr (assign_t& expr) = 0;
            virtual void visitBinaryExpr (binary_t& expr) = 0;
            virtual void visitCallExpr (call_t& expr) = 0;
            virtual void visitGetExpr (get_t& expr) = 0;
            virtual void visitGroupingExpr (grouping_t& expr) = 0;
            virtual void visitLiteralExpr (literal_t& expr) = 0;
            virtual void visitLogicalExpr (logical_t& expr) = 0;
            virtual void visitSetExpr (set_t& expr) = 0;
            virtual void visitSuperExpr (super_t& expr) = 0;
            virtual void visitThisExpr (this_t& expr) = 0;
            virtual void visitUnaryExpr (unary_t& expr) = 0;
            virtual void visitVariableExpr (variable_t& expr) = 0;
        };
public:
    expr_t (void) = default;
    expr_t (expr_t_e type) : m_expr_type(type) {};
    ~expr_t (void) = default;

    inline virtual void accept (expr_t::visitor_t* visitor) = 0;
public:
    expr_t_e m_expr_type;
};

using expr_t_ptr = std::shared_ptr<expr_t>;

} // namespace clox
