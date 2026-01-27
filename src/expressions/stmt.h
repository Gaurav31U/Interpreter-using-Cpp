#pragma once

#include <memory>
#include "visitor.h"

namespace clox
{
class block_stmt_t;
class class_stmt_t;
class expr_stmt_t;
class function_stmt_t;
class if_stmt_t;
class print_stmt_t;
class return_stmt_t;
class var_stmt_t;
class while_stmt_t;
    
class stmt_t
{
public:
    class visitor_t {
        public:
            virtual void visitBlockStmt (block_stmt_t& stmt) = 0;
            virtual void visitClassStmt (class_stmt_t& stmt) = 0;
            virtual void visitExpressionStmt (expr_stmt_t& stmt) = 0;
            virtual void visitFunctionStmt (function_stmt_t& stmt) = 0;
            virtual void visitIfStmt (if_stmt_t& stmt) = 0;
            virtual void visitPrintStmt (print_stmt_t& stmt) = 0;
            virtual void visitReturnStmt (return_stmt_t& stmt) = 0;
            virtual void visitVarStmt (var_stmt_t& stmt) = 0;
            virtual void visitWhileStmt (while_stmt_t& stmt) = 0;
        };
public:
    stmt_t (void) = default;
    ~stmt_t (void) = default;

    inline virtual void accept (stmt_t::visitor_t* visitor) = 0;
};

using stmt_t_ptr = std::shared_ptr<stmt_t>;

} // namespace clox
