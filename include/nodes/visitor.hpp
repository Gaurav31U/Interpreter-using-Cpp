#ifndef VISITORS_HPP
#define VISITORS_HPP

#include "structs.hpp"  // for EvaluateData
#include "expr.hpp"
#include "stmt.hpp"

class PrintVisitor {
public:
    virtual ~PrintVisitor() = default;

    // Expr visitors
    virtual void visitBinaryNode(BinaryNode* node) = 0;
    virtual void visitUnaryNode(UnaryNode* node) = 0;
    virtual void visitLiteralNode(LiteralNode* node) = 0;
    virtual void visitGroupNode(GroupNode* node) = 0;
    virtual void visitAssignVar(AssignVar* stmt) = 0;
    virtual void visitLogical(Logical* stmt) = 0;
    virtual void visitFunctionCall(FunctionCall* stmt) = 0;
    virtual void visitVariableExpr(Variable* expr) = 0;
    virtual void visitGetExpr(GetExpr* expr) = 0;
    virtual void visitSetExpr(SetExpr* expr) = 0;
    virtual void visitThisExpr(ThisExpr* expr) = 0;
    virtual void visitSuperExpr(SuperExpr* expr) = 0;

    virtual void visitExpressionStmt(ExpressionStmt* stmt) = 0;
    virtual void visitPrintStmt(PrintStmt* stmt) = 0;
    virtual void visitVarDecl(VarDecl* stmt) = 0;
    virtual void visitBlock(BlockNode* stmt) = 0;
    virtual void visitIfStmt(IfNode* stmt) = 0;
    virtual void visitWhileStmt(WhileStmt* stmt) = 0;
    virtual void visitForStmt(ForStmt* stmt) = 0;
    virtual void visitFunction(Function* stmt) = 0;
    virtual void visitFunctionReturn(FunctionReturn* stmt) = 0;
    virtual void visitClassStmt(ClassStmt* stmt) = 0;
};

class EvaluateVisitor {
public:
    virtual ~EvaluateVisitor() = default;

    // Expr visitors
    virtual EvaluateData visitBinaryNode(BinaryNode* node) = 0;
    virtual EvaluateData visitUnaryNode(UnaryNode* node) = 0;
    virtual EvaluateData visitLiteralNode(LiteralNode* node) = 0;
    virtual EvaluateData visitGroupNode(GroupNode* node) = 0;
    virtual EvaluateData visitAssignVar(AssignVar* stmt) = 0;
    virtual EvaluateData visitLogical(Logical* stmt) = 0;
    virtual EvaluateData visitFunctionCall(FunctionCall* stmt) = 0;
    virtual EvaluateData visitVariableExpr(Variable* expr) = 0;
    virtual EvaluateData visitGetExpr(GetExpr* expr) = 0;
    virtual EvaluateData visitSetExpr(SetExpr* expr) = 0;
    virtual EvaluateData visitThisExpr(ThisExpr* expr) = 0;
    virtual EvaluateData visitSuperExpr(SuperExpr* expr) = 0;

    // Stmt visitors
    virtual EvaluateData visitExpressionStmt(ExpressionStmt* stmt) = 0;
    virtual EvaluateData visitPrintStmt(PrintStmt* stmt) = 0;
    virtual EvaluateData visitVarDecl(VarDecl* stmt) = 0;
    virtual EvaluateData visitBlock(BlockNode* stmt) = 0;
    virtual EvaluateData visitIfStmt(IfNode* stmt) = 0;
    virtual EvaluateData visitWhileStmt(WhileStmt* stmt) = 0;
    virtual EvaluateData visitForStmt(ForStmt* stmt) = 0;
    virtual EvaluateData visitFunction(Function* stmt) = 0;
    virtual EvaluateData visitFunctionReturn(FunctionReturn* stmt) = 0;
    virtual EvaluateData visitClassStmt(ClassStmt* stmt) = 0;
};

#endif
