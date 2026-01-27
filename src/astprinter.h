#pragma once

#include "expressions/visitor.h"
#include <string>
#include "expressions/expr.h"
#include "token.h"

namespace clox {
class AstPrinter : public expr_t::visitor_t, public stmt_t::visitor_t
{
public:
    void print_ast (expr_t_ptr expr);
    void print_ast (stmt_t_ptr stmt);
    void print_ast (token_t token);
    void print_ast (statement_list_t program);
    virtual void visitBaseExpr (expr_t& expr) override;
    virtual void visitAssignExpr (assign_t& expr) override;
    virtual void visitBinaryExpr (binary_t& expr) override;
    virtual void visitCallExpr (call_t& expr) override;
    virtual void visitGetExpr (get_t& expr) override;
    virtual void visitGroupingExpr (grouping_t& expr) override;
    virtual void visitLiteralExpr (literal_t& expr) override;
    virtual void visitLogicalExpr (logical_t& expr) override;
    virtual void visitSetExpr (set_t& expr) override;
    virtual void visitSuperExpr (super_t& expr) override;
    virtual void visitThisExpr (this_t& expr) override;
    virtual void visitUnaryExpr (unary_t& expr) override;
    virtual void visitVariableExpr (variable_t& expr) override;
    // stmt_t visitor overrides
    virtual void visitBlockStmt (block_stmt_t& stmt) override;
    virtual void visitClassStmt (class_stmt_t& stmt) override;
    virtual void visitExpressionStmt (expr_stmt_t& stmt) override;
    virtual void visitFunctionStmt (function_stmt_t& stmt) override;
    virtual void visitIfStmt (if_stmt_t& stmt) override;
    virtual void visitPrintStmt (print_stmt_t& stmt) override;
    virtual void visitReturnStmt (return_stmt_t& stmt) override;
    virtual void visitVarStmt (var_stmt_t& stmt) override;
    virtual void visitWhileStmt (while_stmt_t& stmt) override;

private:
    std::string indent();
private:
    size_t m_indent = 0;
};

} // namespace clox
