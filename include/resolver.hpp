#ifndef RESOLVER_HPP
#define RESOLVER_HPP

#include "structs.hpp"
#include "interpreter.hpp"
#include "nodes/stmt.hpp"
#include "nodes/expr.hpp"
#include "runtime_error.hpp"

#include <stack>
#include <unordered_map>
#include <vector>
#include <string>

enum FunctionType {
    NONE,
    INITIALIZER,
    FUNCTION,
    METHOD,
};

enum ClassType {
    CLASS_NONE,
    CLASS_,
    SUBCLASS
};

class Resolver : public PrintVisitor {
    private:
        std::stack<std::unordered_map<std::string, bool>> scopes;
        int current_line;
        std::string function_name;
        Interpreter *interpreter;

        FunctionType function_type;
        ClassType class_type;

        void begin_scope();
        void end_scope();
        void declare(const std::string& name);
        void define(const std::string& name);

        void resolve_local(Expr* node, const std::string& name);

    public:
        bool syntax_error;
        Resolver(Interpreter *interpreter) 
            : interpreter(interpreter), syntax_error(false), function_type(FunctionType::NONE), class_type(ClassType::CLASS_NONE){}

        void resolve(Expr* node);
        void resolve(Stmt* node);
        void resolve_stmt(std::vector<std::unique_ptr<Stmt>> &node);

        void resolve_function(Function* stmt, FunctionType function);

        void visitExpressionStmt(ExpressionStmt* stmt) override;
        void visitPrintStmt(PrintStmt* stmt) override;
        void visitVarDecl(VarDecl* stmt) override;
        void visitBlock(BlockNode* stmt) override;
        void visitIfStmt(IfNode* stmt) override;
        void visitWhileStmt(WhileStmt* stmt) override;
        void visitFunction(Function* stmt) override;
        void visitFunctionReturn(FunctionReturn* stmt) override;
        void visitClassStmt(ClassStmt *stmt) override;
        void visitGetExpr(GetExpr* expr) override;
        void visitSetExpr(SetExpr* expr) override;
        void visitThisExpr(ThisExpr* expr) override;
        void visitSuperExpr(SuperExpr* expr) override;

        void visitBinaryNode(BinaryNode* node) override;
        void visitUnaryNode(UnaryNode* node) override;
        void visitLiteralNode(LiteralNode* node) override;
        void visitGroupNode(GroupNode* node) override;
        void visitAssignVar(AssignVar* stmt) override;
        void visitLogical(Logical* stmt) override;
        void visitFunctionCall(FunctionCall* stmt) override;
        void visitForStmt(ForStmt* stmt) override;
        void visitVariableExpr(Variable* expr) override;
};


#endif