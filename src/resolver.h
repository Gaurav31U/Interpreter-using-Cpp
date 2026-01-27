#pragma once

#include "expressions/visitor.h"
#include <string>
#include <stack>
#include <map>
#include "expressions/expr.h"
#include "expressions/stmt.h"
#include "token.h"
#include "environment.h"
#include "interpreter.h"

namespace clox {
class resolver_t : public expr_t::visitor_t, public stmt_t::visitor_t
{
public:
    resolver_t (interpreter_t& interpreter);
public:
    void resolve (statement_list_t program);
    void resolve (stmt_t_ptr stmt);
    void resolve (expr_t_ptr stmt);
        // expr_t visitor overrides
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
    void beginScope (void);
    void endScope (void);
    void declare (const token_t& name);
    void define (const token_t& name);
    void resolveLocal (expr_t* expr, token_t name);
    void resolveFunction (function_stmt_t function, FunctionType type);
    void debugprint_scopes (const std::string& extra_log);
private:
    interpreter_t& m_interpreter;
    std::vector<std::map<std::string, bool>> m_scopes;
    FunctionType m_current_function_type = FunctionType::NONE;
    ClassType m_current_class_type = ClassType::NONE;
};

} // namespace clox
