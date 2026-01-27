#ifndef INTERPRETER_HPP
#define INTERPRETER_HPP

#include "parser/parser.hpp"
#include "nodes/visitor.hpp"
#include "environment.hpp"
#include "function.hpp"
#include "class.hpp"
#include "instance.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <unordered_map>

class Expr;
class Stmt;

class Interpreter : public EvaluateVisitor {
    private:
        std::shared_ptr<Environment> env;
        std::shared_ptr<Environment> global;
        std::unordered_map<Expr*, int> locals; // For local scoping
    public:
        bool runtime_error;

        Interpreter() : runtime_error(false){
            global = std::make_shared<Environment>();
            env = global;
        }

        EvaluateData evaluate(std::unique_ptr<Expr>& node);
        EvaluateData evaluateStmt(std::unique_ptr<Stmt>& node);
        EvaluateData visitBinaryNode(BinaryNode* node) override;
        EvaluateData visitUnaryNode(UnaryNode* node) override;
        EvaluateData visitLiteralNode(LiteralNode* node) override;
        EvaluateData visitGroupNode(GroupNode* node) override;
        EvaluateData visitExpressionStmt(ExpressionStmt* stmt) override;
        EvaluateData visitPrintStmt(PrintStmt* stmt) override;
        EvaluateData visitVarDecl(VarDecl* stmt) override;
        EvaluateData visitAssignVar(AssignVar* stmt) override;
        EvaluateData visitBlock(BlockNode* stmt) override;
        EvaluateData visitIfStmt(IfNode* stmt) override;
        EvaluateData visitLogical(Logical* stmt) override;
        EvaluateData visitWhileStmt(WhileStmt* stmt) override;
        EvaluateData visitForStmt(ForStmt* stmt) override;
        EvaluateData visitFunctionCall(FunctionCall* stmt) override;
        EvaluateData visitFunction(Function* stmt) override;
        EvaluateData visitFunctionReturn(FunctionReturn* stmt) override;
        EvaluateData visitVariableExpr(Variable* expr) override;
        EvaluateData visitClassStmt(ClassStmt* stmt) override;
        EvaluateData visitGetExpr(GetExpr* expr) override;
        EvaluateData visitSetExpr(SetExpr* expr) override;
        EvaluateData visitThisExpr(ThisExpr* expr) override;
        EvaluateData visitSuperExpr(SuperExpr* expr) override;

        void evaluate_block(std::vector<std::unique_ptr<Stmt>> &stmt, std::shared_ptr<Environment> &environ);
        void init_native_functions();

        EvaluateData nil_data();
        void print_num_runtime_error(int line);
        void print_function_runtime_error(int line);

        bool is_truthy(EvaluateData data);
        void print_result(EvaluateData data);

        int handle_statements(std::vector<std::unique_ptr<Stmt>> &node);

        std::shared_ptr<Environment> take_env() { return env; }
        void set_env(std::shared_ptr<Environment> new_env) { env = new_env; }

        void print_data_value(EvaluateData data){
            std::visit([](auto&& value) {
                std::cout << value << std::endl;
            }, data.value);
        }

        EvaluateData lookup_var(std::string name, Expr *expr){
            auto it = locals.find(expr);
            if (it != locals.end()){
                return env->get_at(it->second, name);
            } else {
                return global->get(name);
            }
        }

        void resolve(Expr *expr, int depth){
            locals[expr] = depth;
        }
};

static EvaluateData clock_function(std::vector<EvaluateData> args);

#endif