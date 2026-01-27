#ifndef STMT_HPP
#define STMT_HPP

#include "structs.hpp"

#include <string>
#include <memory>
#include <vector>

class PrintVisitor;
class EvaluateVisitor;
class Expr;

class Stmt {
    public:
        int line;
        virtual void accept(PrintVisitor& visitor) = 0;
        virtual EvaluateData accept(EvaluateVisitor& visitor) = 0;
};

class ExpressionStmt : public Stmt {
    public:
        std::unique_ptr<Expr> expression;

        ExpressionStmt(std::unique_ptr<Expr> expr) : expression(std::move(expr)) {}

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
};

class PrintStmt : public Stmt {
    public:
        std::unique_ptr<Expr> expression;

        PrintStmt(std::unique_ptr<Expr> expr, int line) : expression(std::move(expr)) { this->line = line; }
    
        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
};

class VarDecl : public Stmt {
    public:
        std::string name;
        std::unique_ptr<Expr> initializer;

        VarDecl(std::string name, std::unique_ptr<Expr> init, int line) 
        : name(std::move(name)), initializer(std::move(init)) { this->line = line; }

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
};

class IfNode : public Stmt {
    public:
        std::unique_ptr<Expr> condition; 
        std::unique_ptr<Stmt> branch;
        std::unique_ptr<Stmt> else_branch;
        
        IfNode(std::unique_ptr<Expr> condition, std::unique_ptr<Stmt> branch, std::unique_ptr<Stmt> else_branch)
            : condition(std::move(condition)), branch(std::move(branch)), else_branch(std::move(else_branch)){}
        
        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
};

class WhileStmt : public Stmt {
    public:
        std::unique_ptr<Expr> condition;
        std::unique_ptr<Stmt> body;

        WhileStmt(std::unique_ptr<Expr> condition, std::unique_ptr<Stmt> body)
            : condition(std::move(condition)), body(std::move(body)) {}

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
};

class ForStmt : public Stmt {
    public:
        std::unique_ptr<Stmt> initializer;
        std::unique_ptr<Expr> condition;
        std::unique_ptr<Expr> increment;
        std::unique_ptr<Stmt> body;

        ForStmt(std::unique_ptr<Stmt> initializer, std::unique_ptr<Expr> condition, std::unique_ptr<Expr> increment,
                std::unique_ptr<Stmt> body)
            : initializer(std::move(initializer)), condition(std::move(condition)), increment(std::move(increment)), body(std::move(body)){}

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
};

class Function : public Stmt {
    public:
        std::string name; 
        std::vector<std::string> arguments;
        std::vector<std::unique_ptr<Stmt>> body;

        Function(std::string name, std::vector<std::string> arguments, std::vector<std::unique_ptr<Stmt>> body)
            : name(name), arguments(arguments), body(std::move(body)){}

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
};

class FunctionReturn : public Stmt {
    public:
        std::unique_ptr<Expr> value;

        FunctionReturn(std::unique_ptr<Expr> value, int line) : value(std::move(value)) { this->line = line; }

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
};

class BlockNode : public Stmt {
    public:
        std::vector<std::unique_ptr<Stmt>> block;

        BlockNode() = default;
        BlockNode(std::vector<std::unique_ptr<Stmt>> block) : block(std::move(block)){}

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
};

class ClassStmt : public Stmt {
    public:
        std::vector<std::unique_ptr<Function>> methods;
        std::unique_ptr<Expr> superclass;
        std::string name;

        ClassStmt(std::vector<std::unique_ptr<Function>> fn, std::unique_ptr<Expr> superclass, std::string name) 
            : methods(std::move(fn)), superclass(std::move(superclass)), name(name){}

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
};


#endif