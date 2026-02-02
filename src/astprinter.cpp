#include "astprinter.h"

#include "expressions/assign.h"
#include "expressions/call.h"
#include "expressions/binary.h"
#include "expressions/literal.h"
#include "expressions/grouping.h"
#include "expressions/unary.h"
#include "expressions/function_stmt.h"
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
    std::cout << "(call TBD)";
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
    std::cout << expr.m_value;
}
void AstPrinter::visitLogicalExpr (logical_t& expr) {
    std::cout << "(logical TBD)";
    
}
void AstPrinter::visitSetExpr (set_t& expr) {
    std::cout << "(set TBD)";
}
void AstPrinter::visitSuperExpr (super_t& expr) {
    std::cout << "(super TBD)";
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
    std::cout << "(var TBD)";
}
void AstPrinter::visitBlockStmt (block_stmt_t& stmt) {
    std::cout << "(blockstmt TBD)" << std::endl;
}
void AstPrinter::visitClassStmt (class_stmt_t& stmt) {
    std::cout << "(classstmt TBD)" << std::endl;
}
void AstPrinter::visitExpressionStmt (expr_stmt_t& stmt) {
    std::cout << "(exprstmt TBD)" << std::endl;
}
void AstPrinter::visitFunctionStmt (function_stmt_t& stmt) {
    std::cout << "(funstmt " << stmt.m_name.m_lexeme << "(";
    for (const auto& p: stmt.m_params) {
        std::cout << p.m_lexeme << ", ";
    }
    std::cout << ") {" << std::endl;
    for (const auto& s: stmt.m_body) {
        std::cout << " ";
        s->accept (this);
    }
    std::cout << std::endl << "})" << std::endl;
}
void AstPrinter::visitIfStmt (if_stmt_t& stmt) {
    std::cout << "(ifstmt TBD)" << std::endl;
}
void AstPrinter::visitPrintStmt (print_stmt_t& stmt) {
    std::cout << "(printstmt TBD)" << std::endl;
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

} // namespace clox