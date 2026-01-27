#include "astprinter.h"

#include "expressions/assign.h"
#include "expressions/call.h"
#include "expressions/binary.h"
#include "expressions/literal.h"
#include "expressions/grouping.h"
#include "expressions/super.h"
#include "expressions/unary.h"
#include "expressions/variable.h"
#include "expressions/class_stmt.h"
#include "expressions/expr_stmt.h"
#include "expressions/function_stmt.h"
#include "expressions/print_stmt.h"
#include "expressions/return_stmt.h"
#include <iostream>

namespace clox {

void AstPrinter::print_ast (expr_t_ptr expr)
{
    return expr->accept (this);
    std::cout << std::endl;
}
void AstPrinter::print_ast (stmt_t_ptr stmt) {
    stmt->accept (this);
}
void AstPrinter::print_ast (token_t token) {
    std::cout << indent() << "[" << token.m_lexeme << ", " << token.m_literal << " (" << token.m_line << ") - " << static_cast<int>(token.m_type) << "]" << std::endl;
}

void AstPrinter::print_ast (statement_list_t program)
{
    std::cout << "AST:" << std::endl;
    for (const auto& s: program) {
        print_ast (s);
    }
    std::cout << std::endl << "end AST" << std::endl;
}

void AstPrinter::visitBaseExpr (expr_t& expr) {
    std::cout << "(base)";
}
void AstPrinter::visitAssignExpr (assign_t& expr) {
    std::cout << "(= ";
    std::cout << expr.m_name.m_lexeme;
    std::cout << " ";
    expr.m_value->accept(this);
    std::cout << ")";
}
void AstPrinter::visitBinaryExpr (binary_t& expr) {
    std::cout << "(" + expr.m_operator.m_lexeme + " ";
    expr.m_left->accept(this);
    std::cout << " ";
    expr.m_right->accept(this);
    std::cout << ")";
}
void AstPrinter::visitCallExpr (call_t& expr) {
    std::cout << indent() << "(callexpr" << std::endl;
    m_indent += 1;
    std::cout << indent() << "callee:" << std::endl;
    expr.m_callee->accept(this);
    std::cout << indent() << "arguments: {" << std::endl;
    m_indent += 1;
    for (auto a: expr.m_arguments) {
        a->accept(this);
    }
    m_indent -= 1;
    std::cout << indent() << "}" << std::endl;
    m_indent -= 1;
    std::cout << indent() << ")" << std::endl;
}
void AstPrinter::visitGetExpr (get_t& expr) {
    std::cout << "(get TBD)";
}
void AstPrinter::visitGroupingExpr (grouping_t& expr) {
    std::cout << "(group ";
    expr.m_expression->accept(this);
    std::cout << ")";
}
void AstPrinter::visitLiteralExpr (literal_t& expr) {
    // std::cout << indent() << "literal: " << expr.m_value << std::endl;
    std::cout << expr.m_value;
}
void AstPrinter::visitLogicalExpr (logical_t& expr) {
    std::cout << "(logical TBD)";
    
}
void AstPrinter::visitSetExpr (set_t& expr) {
    std::cout << "(set TBD)";
}
void AstPrinter::visitSuperExpr (super_t& expr) {
    std::cout << indent() << "(superexpr" << std::endl;
    m_indent += 1;
    print_ast (expr.m_keyword);
    print_ast (expr.m_method);
    m_indent -= 1;
    std::cout << indent() << ")" << std::endl;
}
void AstPrinter::visitThisExpr (this_t& expr) {
    std::cout << "(this TBD)";
}
void AstPrinter::visitUnaryExpr (unary_t& expr) {
    std::cout << "(" << expr.m_operator.m_lexeme << " ";
    expr.m_right->accept(this);
    std::cout << ")";
}
void AstPrinter::visitVariableExpr (variable_t& expr) {
    std::cout << indent() << "(varexpr" << std::endl;
    m_indent += 1;
    print_ast(expr.m_name);
    m_indent -= 1;
    std::cout << indent() << ")" << std::endl;
}
void AstPrinter::visitBlockStmt (block_stmt_t& stmt) {
    std::cout << "(blockstmt TBD)" << std::endl;
}
void AstPrinter::visitClassStmt (class_stmt_t& stmt) {
    std::cout << indent() << "(classstmt " << std::endl; 
    m_indent += 1;
    print_ast (stmt.m_name);
    std::cout << indent() << "methods: {" << std::endl;
    m_indent += 1;
    for (auto m: stmt.m_methods) {
        print_ast (m);
    }
    m_indent -= 1;
    std::cout << indent() << "}" << std::endl;
    std::cout << indent() << "superklass:" << std::endl;
    if (stmt.m_superclass == nullptr) {
        std::cout << indent() << "[-]" << std::endl;
    }
    else {
        stmt.m_superclass->accept(this);
    }
    m_indent -= 1;
    std::cout << indent() << ")" << std::endl;
}
void AstPrinter::visitExpressionStmt (expr_stmt_t& stmt) {
    std::cout << indent() << "(exprstmt" << std::endl;
    m_indent += 1;
    stmt.m_expr->accept(this);
    m_indent -= 1;
    std::cout << indent() << ")" << std::endl;
}
void AstPrinter::visitFunctionStmt (function_stmt_t& stmt) {
    std::cout << indent() << "(funstmt " << std::endl;
    m_indent += 1;
    print_ast (stmt.m_name);
    std::cout << indent() << "arguments: {" << std::endl;
    m_indent += 1;
    for (const auto& p: stmt.m_params) {
        print_ast(p);
    }
    m_indent -= 1;
    std::cout << indent() << "}" << std::endl;
    std::cout << indent() << "body: {" << std::endl;
    m_indent += 1;
    for (const auto& s: stmt.m_body) {
        s->accept (this);
    }
    m_indent -= 1;
    std::cout << indent() << "}" << std::endl;
    m_indent -= 1;
    std::cout << indent() << ")" << std::endl;
}
void AstPrinter::visitIfStmt (if_stmt_t& stmt) {
    std::cout << "(ifstmt TBD)" << std::endl;
}
void AstPrinter::visitPrintStmt (print_stmt_t& stmt) {
    std::cout << indent() << "(printstmt" << std::endl;
    m_indent += 1;
    stmt.m_expr->accept(this);
    m_indent -= 1;
    std::cout << indent() << ")" << std::endl;
}

void AstPrinter::visitReturnStmt (return_stmt_t& stmt) {
    std::cout << "(returnstmt ";
    std::cout << stmt.m_keyword.m_lexeme;
    std::cout << " ";
    stmt.m_value->accept(this);
    std::cout << ")";
}
void AstPrinter::visitVarStmt (var_stmt_t& stmt) {
    std::cout << "(varstmt TBD)" << std::endl;
}

void AstPrinter::visitWhileStmt (while_stmt_t& stmt) {
    std::cout << "(whilestmt TBD)" << std::endl;
}

std::string AstPrinter::indent() {
    std::string retval = "";
    for (size_t c = 0; c < m_indent; ++c) {
        retval = retval + " ";
    }
    return retval;
}
} // namespace clox