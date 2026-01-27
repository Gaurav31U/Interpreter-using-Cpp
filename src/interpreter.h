#pragma once

#include "expressions/visitor.h"
#include <string>
#include <map>
#include "expressions/expr.h"
#include "expressions/stmt.h"
#include "token.h"
#include "environment.h"
#include "astprinter.h"

namespace clox {
class interpreter_t : public expr_t::visitor_t, public stmt_t::visitor_t
{
public:
    interpreter_t (void);
public:
    std::string interpret (statement_list_t program);
    env_var_t_ptr evaluate (expr_t_ptr expr);
    void resolve (expr_t* expr, size_t depth);
    std::shared_ptr<Environment> get_globals (void) const {return m_globals;};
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
    void executeBlock (std::vector<stmt_t_ptr> statements, std::shared_ptr<Environment> env);

public:
    std::shared_ptr<Environment> m_environment;

private:
    void execute (stmt_t_ptr stmt);
    bool isTruthy (const env_var_t_ptr& expr);
    void checkNumberOperand (const token_t& op, expr_t_e e1);
    void checkNumberOperands (const token_t& op, expr_t_e e1, expr_t_e e2);
    env_var_t_ptr lookupVariable (token_t name, expr_t* expr);
    
private:
    env_var_t_ptr m_interpreted_value;
    std::shared_ptr<Environment> m_globals;
    std::shared_ptr<clock_fct> m_clock_fct;
    std::shared_ptr<dump_fct> m_dump_fct;
    std::map<expr_t*, size_t> m_locals;
    AstPrinter m_ast_printer;
};

} // namespace clox
