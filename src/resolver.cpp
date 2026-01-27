#include "resolver.h"

#include "expressions/assign.h"
#include "expressions/binary.h"
#include "expressions/call.h"
#include "expressions/get.h"
#include "expressions/grouping.h"
#include "expressions/literal.h"
#include "expressions/logical.h"
#include "expressions/set.h"
#include "expressions/super.h"
#include "expressions/this.h"
#include "expressions/unary.h"
#include "expressions/variable.h"
#include "expressions/block_stmt.h"
#include "expressions/class_stmt.h"
#include "expressions/expr_stmt.h"
#include "expressions/if_stmt.h"
#include "expressions/print_stmt.h"
#include "expressions/return_stmt.h"
#include "expressions/var_stmt.h"
#include "expressions/while_stmt.h"
#include "utils.h"
#include <iostream>
#include "exception.h"
#include "astprinter.h"
#include "lox_function.h"

namespace clox {

resolver_t::resolver_t (interpreter_t& interpreter)
  : m_interpreter (interpreter)
{
    m_scopes.emplace_back(std::map<std::string, bool>{});
}

void resolver_t::resolve (statement_list_t program)
{
    for (const auto& s: program) {
        resolve (s);
    }
}

void resolver_t::resolve (stmt_t_ptr stmt) {
    stmt->accept (this);
}

void resolver_t::resolve (expr_t_ptr stmt) {
    stmt->accept (this);
}

void resolver_t::visitBaseExpr (expr_t& expr) {
}

void resolver_t::visitAssignExpr (assign_t& expr) {
    resolve (expr.m_value);
    // std::cout << "DBG resolve visitAssign (" << expr.m_name.m_lexeme << ")" << std::endl;
    resolveLocal (&expr, expr.m_name);
}

void resolver_t::visitBinaryExpr (binary_t& expr) {
    resolve (expr.m_left);
    resolve (expr.m_right);
}

void resolver_t::visitCallExpr (call_t& expr) {
    resolve (expr.m_callee);

    for (auto argument : expr.m_arguments) {
        resolve (argument);
    }
}

void resolver_t::visitGetExpr (get_t& expr) {
    resolve (expr.m_object);
}

void resolver_t::visitGroupingExpr (grouping_t& expr) {
    resolve (expr.m_expression);
}

void resolver_t::visitLiteralExpr (literal_t& expr) {
}

void resolver_t::visitLogicalExpr (logical_t& expr) {
    resolve (expr.m_left);
    resolve (expr.m_right);
}

void resolver_t::visitSetExpr (set_t& expr) {
    resolve (expr.m_value);
    resolve (expr.m_object);
}

void resolver_t::visitSuperExpr (super_t& expr) {
    if (m_current_class_type == ClassType::NONE) {
        auto errmsg = parse_error (expr.m_keyword, "Can't use 'super' outside of a class.");
        std::cerr << errmsg << std::endl;
        throw ParseError();
    } else if (m_current_class_type != ClassType::SUBCLASS) {
        auto errmsg = parse_error (expr.m_keyword, "Can't use 'super' in a class with no superclass.");
        std::cerr << errmsg << std::endl;
        throw ParseError();
    }
    resolveLocal (&expr, expr.m_keyword);
}

void resolver_t::visitThisExpr (this_t& expr) {
    if (m_current_class_type == ClassType::NONE) {
        auto errmsg = parse_error (expr.m_keyword, "Can't use 'this' outside of a class.");
        std::cerr << errmsg << std::endl;
        throw ParseError();
    }
    resolveLocal (&expr, expr.m_keyword);
}

void resolver_t::visitUnaryExpr (unary_t& expr) {
    resolve (expr.m_right);
}

void resolver_t::visitVariableExpr (variable_t& expr) {
    // std::cout << "DBG visitVariable1 (" << expr.m_name.m_lexeme << ")" << std::endl;
    if (!m_scopes.empty()) {
        auto sit = m_scopes.back();
        auto me = sit.find(expr.m_name.m_lexeme);
        if (me != sit.end()) {
            // std::cout << "DBG visitVariable2 (" << expr.m_name.m_lexeme << ")" << std::endl;
            if (me->second == false) {
                auto errmsg = parse_error (expr.m_name, "Can't read local variable in its own initializer.");
                std::cerr << errmsg << std::endl;
                throw ParseError();
            }
        }
    }

    // std::cout << "DBG visitVariable3 (" << expr.m_name.m_lexeme << ")" << std::endl;
    resolveLocal (&expr, expr.m_name);
}

void resolver_t::visitBlockStmt (block_stmt_t& stmt) {
    beginScope();
    resolve (stmt.m_statements);
    endScope();
}

void resolver_t::visitClassStmt (class_stmt_t& stmt) {
    auto t_enclosing_class = m_current_class_type;
    m_current_class_type = ClassType::CLASS;
    declare (stmt.m_name);
    define (stmt.m_name);
    if (stmt.m_superclass != nullptr) {
        if (stmt.m_name.m_lexeme == stmt.m_superclass->m_name.m_lexeme) {
            auto errmsg = parse_error (stmt.m_superclass->m_name, "A class can't inherit from itself.");
            std::cerr << errmsg << std::endl;
            throw ParseError();
        }
        m_current_class_type = ClassType::SUBCLASS;
        resolve (stmt.m_superclass);
    }
    if (stmt.m_superclass != nullptr) {
        beginScope();
        if (!m_scopes.empty()) {
            auto& t_scope = m_scopes.back();
            t_scope.insert ({"super", true});
        }
    }
    beginScope();
    if (!m_scopes.empty()) {
        auto& t_scope = m_scopes.back();
        t_scope.insert ({"this", true});
    }

    for (auto& f: stmt.m_methods) {
        FunctionType decl = FunctionType::METHOD;
        if (f->m_name.m_lexeme == "init") decl = FunctionType::INITIALIZER;
        resolveFunction (*f, decl);
    }
    endScope();
    if (stmt.m_superclass != nullptr) {
        endScope();
    }
    m_current_class_type = t_enclosing_class;
}

void resolver_t::visitExpressionStmt (expr_stmt_t& stmt) {
    resolve (stmt.m_expr);
}

void resolver_t::visitFunctionStmt (function_stmt_t& stmt) {
    declare (stmt.m_name);
    define (stmt.m_name);
    resolveFunction (stmt, FunctionType::FUNCTION);
}

void resolver_t::visitIfStmt (if_stmt_t& stmt) {
    resolve (stmt.m_condition);
    resolve (stmt.m_then_branch);
    if (stmt.m_else_branch != nullptr) resolve(stmt.m_else_branch);
}

void resolver_t::visitPrintStmt (print_stmt_t& stmt) {
    resolve (stmt.m_expr);
}

void resolver_t::visitReturnStmt (return_stmt_t& stmt) {
    if (m_current_function_type == FunctionType::NONE) {
        auto errmsg = parse_error (stmt.m_keyword, "Can't return from top-level code.");
        std::cerr << errmsg << std::endl;
        throw ParseError();
    }
    if (stmt.m_value != nullptr) {
        if (m_current_function_type == FunctionType::INITIALIZER) {
            auto errmsg = parse_error (stmt.m_keyword, "Can't return a value from an initializer.");
            std::cerr << errmsg << std::endl;
            throw ParseError();    
        }
        resolve (stmt.m_value);
    }
}

void resolver_t::visitVarStmt (var_stmt_t& stmt) {
    declare (stmt.m_name);
    if (stmt.m_initializer != nullptr) {
      resolve (stmt.m_initializer);
    }
    define (stmt.m_name);
}

void resolver_t::visitWhileStmt (while_stmt_t& stmt) {
    resolve (stmt.m_condition);
    resolve (stmt.m_body);
}

void resolver_t::beginScope() {
    m_scopes.emplace_back(std::map<std::string, bool>{});
}

void resolver_t::endScope() {
    m_scopes.pop_back();
}

void resolver_t::declare (const token_t& name) {
    if (m_scopes.empty()) return;

    auto& t_scope = m_scopes.back();
    auto& global_scope = m_scopes[0];
    if (&t_scope != &global_scope) {
        if (t_scope.find(name.m_lexeme) != t_scope.end()) {
            auto errmsg = parse_error (name, "Already a variable with this name in this scope.");
            std::cerr << errmsg << std::endl;
            throw ParseError();
        }
    }
    // std::cout << "DBG insert [" << name.m_lexeme << "] into scope" << std::endl;
    t_scope.insert ({name.m_lexeme, false});
}

void resolver_t::define (const token_t& name) {
    if (m_scopes.empty()) return;

    // std::cout << "DBG finalizing [" << name.m_lexeme << "] into scope" << std::endl;
    auto& t_scope = m_scopes.back();
    t_scope[name.m_lexeme] = true;
}

void resolver_t::resolveLocal (expr_t* expr, token_t name) {
    // std::cout << "DBG resolving local [" << name.m_lexeme << "]" << std::endl;
    for (int i = m_scopes.size() -1; i >= 0; i--) {
        if (m_scopes[i].find (name.m_lexeme) != m_scopes[i].end()) {
            // std::cout << "DBG resolving local [" << name.m_lexeme << "] at distance " << m_scopes.size() - 1 - i << "(" << m_scopes.size() << ")" << std::endl;
            m_interpreter.resolve (expr, m_scopes.size() - 1 - i);
            return;
        }
    }
}

void resolver_t::resolveFunction (function_stmt_t function, FunctionType type) {
    FunctionType enclosing_function_type = m_current_function_type;
    m_current_function_type = type;
    beginScope();
    for (auto param: function.m_params) {
        declare (param);
        define (param);
    }
    resolve (function.m_body);
    endScope();
    m_current_function_type = enclosing_function_type;
}

void resolver_t::debugprint_scopes(const std::string& extra_log) {
    std::cout << "m_scopes ("<< extra_log << "): " << std::endl;
    for (auto s: m_scopes) {
        std::cout << "scope {" << std::endl;
        for (auto i: s) {
            std::cout << "\t" << i.first << ", " << i.second << std::endl;
        }
        std::cout << "}" << std::endl;
    }
}

} // namespace clox
