#include "nodes/expr.hpp"
#include "nodes/visitor.hpp"

void BinaryNode::accept(PrintVisitor& visitor) {
    visitor.visitBinaryNode(this);
}

void UnaryNode::accept(PrintVisitor& visitor) {
    visitor.visitUnaryNode(this);
}

void LiteralNode::accept(PrintVisitor& visitor) {
    visitor.visitLiteralNode(this);
}

void GroupNode::accept(PrintVisitor& visitor) {
    visitor.visitGroupNode(this);
}

EvaluateData LiteralNode::accept(EvaluateVisitor& visitor) {
    return visitor.visitLiteralNode(this);
}

EvaluateData BinaryNode::accept(EvaluateVisitor& visitor) {
    return visitor.visitBinaryNode(this);
}

EvaluateData UnaryNode::accept(EvaluateVisitor& visitor) {
    return visitor.visitUnaryNode(this);
}

EvaluateData GroupNode::accept(EvaluateVisitor& visitor) {
    return visitor.visitGroupNode(this);
}

EvaluateData ExpressionStmt::accept(EvaluateVisitor& visitor) {
    return visitor.visitExpressionStmt(this);
}

EvaluateData PrintStmt::accept(EvaluateVisitor& visitor) {
    return visitor.visitPrintStmt(this);
}

EvaluateData VarDecl::accept(EvaluateVisitor& visitor) {
    return visitor.visitVarDecl(this);
}

EvaluateData AssignVar::accept(EvaluateVisitor& visitor) {
    return visitor.visitAssignVar(this);
}

void AssignVar::accept(PrintVisitor& visitor) {
    visitor.visitAssignVar(this);
}

EvaluateData BlockNode::accept(EvaluateVisitor& visitor) {
    return visitor.visitBlock(this);
}

EvaluateData IfNode::accept(EvaluateVisitor& visitor) {
    return visitor.visitIfStmt(this);
}

EvaluateData Logical::accept(EvaluateVisitor& visitor) {
    return visitor.visitLogical(this);
}

void Logical::accept(PrintVisitor& visitor) {
    visitor.visitLogical(this);
}

EvaluateData WhileStmt::accept(EvaluateVisitor& visitor) {
    return visitor.visitWhileStmt(this);
}

EvaluateData ForStmt::accept(EvaluateVisitor& visitor) {
    return visitor.visitForStmt(this);
}

void FunctionCall::accept(PrintVisitor& visitor) {
    return visitor.visitFunctionCall(this);
}

EvaluateData FunctionCall::accept(EvaluateVisitor& visitor) {
    return visitor.visitFunctionCall(this);
}

EvaluateData Function::accept(EvaluateVisitor& visitor) {
    return visitor.visitFunction(this);
}

EvaluateData FunctionReturn::accept(EvaluateVisitor& visitor) {
    return visitor.visitFunctionReturn(this);
}

void ExpressionStmt::accept(PrintVisitor& visitor) {
    visitor.visitExpressionStmt(this);
}

void PrintStmt::accept(PrintVisitor& visitor) {
    visitor.visitPrintStmt(this);
}

void VarDecl::accept(PrintVisitor& visitor) {
    visitor.visitVarDecl(this);
}

void BlockNode::accept(PrintVisitor& visitor) {
    visitor.visitBlock(this);
}

void IfNode::accept(PrintVisitor& visitor) {
    visitor.visitIfStmt(this);
}

void WhileStmt::accept(PrintVisitor& visitor) {
    visitor.visitWhileStmt(this);
}

void ForStmt::accept(PrintVisitor& visitor) {
    visitor.visitForStmt(this);
}

void Function::accept(PrintVisitor& visitor) {
    visitor.visitFunction(this);
}

void FunctionReturn::accept(PrintVisitor& visitor) {
    visitor.visitFunctionReturn(this);
}

void Variable::accept(PrintVisitor& visitor) {
    visitor.visitVariableExpr(this);
}

EvaluateData Variable::accept(EvaluateVisitor& visitor) {
    return visitor.visitVariableExpr(this);
}

void ClassStmt::accept(PrintVisitor& visitor){
    visitor.visitClassStmt(this);
}

EvaluateData ClassStmt::accept(EvaluateVisitor& visitor){
    return visitor.visitClassStmt(this);
}

void GetExpr::accept(PrintVisitor& visitor){
    visitor.visitGetExpr(this);
}

EvaluateData GetExpr::accept(EvaluateVisitor& visitor){
    return visitor.visitGetExpr(this);
}

void SetExpr::accept(PrintVisitor& visitor){
    visitor.visitSetExpr(this);
}

EvaluateData SetExpr::accept(EvaluateVisitor& visitor){
    return visitor.visitSetExpr(this);
}

void ThisExpr::accept(PrintVisitor& visitor){
    visitor.visitThisExpr(this);
}

EvaluateData ThisExpr::accept(EvaluateVisitor& visitor){
    return visitor.visitThisExpr(this);
}

void SuperExpr::accept(PrintVisitor& visitor){
    visitor.visitSuperExpr(this);
}

EvaluateData SuperExpr::accept(EvaluateVisitor& visitor){
    return visitor.visitSuperExpr(this);
}