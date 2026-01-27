#ifndef ASTPRINTER_HPP
#define ASTPRINTER_HPP

#include "nodes/visitor.hpp"
#include "helper.hpp"

class ASTPrinter : public PrintVisitor {
    public:
        void visitBinaryNode(BinaryNode *node) override {
            std::cout << "(" << type_to_lexeme[node->op_type] << " ";
            node->left->accept(*this);
            std::cout << " ";
            node->right->accept(*this);
            std::cout << ")";
        }

        void visitLiteralNode(LiteralNode *node) override {
            if (node->type == NUMBER){
                std::cout << format_num(node->data, PARSING);
            } else {
                std::cout << node->data;
            }
        }

        void visitUnaryNode(UnaryNode* node) override{
            std::cout << "(" << type_to_lexeme[node->op_type] << " ";
            node->right->accept(*this);
            std::cout << ")";
        }

        void visitGroupNode(GroupNode* node) override{
            std::cout << "(group ";
            node->expression->accept(*this);
            std::cout << ")";
        }

        void visitAssignVar(AssignVar* node) override {}
        void visitLogical(Logical* stmt) override {}
        void visitFunctionCall(FunctionCall* stmt) override {}

        void visitExpressionStmt(ExpressionStmt* stmt) override {}
        void visitPrintStmt(PrintStmt* stmt) override {}
        void visitVarDecl(VarDecl* stmt) override {}
        void visitBlock(BlockNode* stmt) override {}
        void visitIfStmt(IfNode* stmt) override {}
        void visitWhileStmt(WhileStmt* stmt) override {}
        void visitForStmt(ForStmt* stmt) override {}
        void visitFunction(Function* stmt) override {}
        void visitFunctionReturn(FunctionReturn* stmt) override {}
        void visitVariableExpr(Variable* expr) override {}
        void visitClassStmt(ClassStmt* stmt) override {}
        void visitGetExpr(GetExpr* expr) override {}
        void visitSetExpr(SetExpr* expr) override {}
        void visitThisExpr(ThisExpr* expr) override {}
        void visitSuperExpr(SuperExpr* expr) override {}
};

#endif