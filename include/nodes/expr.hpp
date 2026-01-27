#ifndef EXPR_HPP
#define EXPR_HPP

#include "structs.hpp"

#include <iostream>
#include <memory>
#include <vector>
#include <utility>
#include <variant>
#include <optional>
#include <string>

class PrintVisitor;
class EvaluateVisitor;

enum class ExprType {
    LITERAL, BINARY, UNARY, GROUP, ASSIGN, LOGICAL, VARIABLE, FUNCTION_CALL, SET, GET, THIS, SUPER,
};

inline std::string exprTypeToString(ExprType type) {
    switch (type) {
        case ExprType::LITERAL:        return "LITERAL";
        case ExprType::BINARY:         return "BINARY";
        case ExprType::UNARY:          return "UNARY";
        case ExprType::GROUP:          return "GROUP";
        case ExprType::ASSIGN:         return "ASSIGN";
        case ExprType::LOGICAL:        return "LOGICAL";
        case ExprType::VARIABLE:       return "VARIABLE";
        case ExprType::FUNCTION_CALL:  return "FUNCTION_CALL";
        case ExprType::SET:            return "SET";
        case ExprType::GET:            return "GET";
        default:                       return "UNKNOWN";
    }
}

inline void printExprType(ExprType type) {
    std::cout << exprTypeToString(type) << std::endl;
}

class Expr {
    public:
        int line;
        virtual void accept(PrintVisitor& visitor) = 0;
        virtual EvaluateData accept(EvaluateVisitor& visitor) = 0;
        virtual ExprType expr_type() const = 0;
};

class LiteralNode : public Expr {
    public:
        TokenType type; // STRING, NUM, IDENTIFIER, TRUE, FALSE, NIL
        std::string data;

        LiteralNode(TokenType type, std::string data, int line): type(type), data(data) {this->line = line; }
        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
        ExprType expr_type() const override { return ExprType::LITERAL; }
};

class BinaryNode : public Expr {
    public:
        std::unique_ptr<Expr> left;
        std::unique_ptr<Expr> right;

        TokenType op_type; // ADD, SUB, MUL, DIV

        BinaryNode(TokenType op, std::unique_ptr<Expr> left, std::unique_ptr<Expr> right, int line)
            : left(std::move(left)), right(std::move(right)), op_type(op) {this->line = line; }

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
        ExprType expr_type() const override { return ExprType::BINARY; }
};

class UnaryNode : public Expr {
    public:
        std::unique_ptr<Expr> right; // Store literal to right

        TokenType op_type; // BANG_EQUAL, MINUS (for negative)

        UnaryNode(TokenType op, std::unique_ptr<Expr> right, int line)
            : op_type(op), right(std::move(right)) {this->line = line; }

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
        ExprType expr_type() const override { return ExprType::UNARY; }
};

class GroupNode : public Expr { // Handles brackets
    public:
        std::unique_ptr<Expr> expression;

        GroupNode(std::unique_ptr<Expr> expr, int ln)
            : expression(std::move(expr)) { this->line = ln; }

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
        ExprType expr_type() const override { return ExprType::GROUP; }
};

class AssignVar : public Expr {
    public:
        std::unique_ptr<Expr> value; // Store variable name node
        std::string name;

        AssignVar(std::unique_ptr<Expr> value, std::string name)
            : value(std::move(value)), name(name) {}

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
        ExprType expr_type() const override { return ExprType::ASSIGN; }
};

class Logical : public Expr {
    public:
        std::unique_ptr<Expr> left;
        std::unique_ptr<Expr> right;
        TokenType op;

        Logical(std::unique_ptr<Expr> left, std::unique_ptr<Expr> right, TokenType op)
            : left(std::move(left)), right(std::move(right)), op(op) {}

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
        ExprType expr_type() const override { return ExprType::LOGICAL; }
};

class Variable : public Expr {
    public:
        std::string name;

        Variable(std::string name, int line): name(name) { this->line = line; }

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
        ExprType expr_type() const override { return ExprType::VARIABLE; }
};

class FunctionCall : public Expr {
    public:
        std::unique_ptr<Expr> callee;
        std::vector<std::unique_ptr<Expr>> arguments;
        int line;

        FunctionCall(std::unique_ptr<Expr> callee, std::vector<std::unique_ptr<Expr>> args, int line)
            : callee(std::move(callee)), arguments(std::move(args)) { this->line = line; }

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
        ExprType expr_type() const override { return ExprType::FUNCTION_CALL; }
};

class GetExpr : public Expr {
    public:
        std::unique_ptr<Expr> object;
        std::string name;

        GetExpr(std::unique_ptr<Expr> expr, std::string name, int line)
            : object(std::move(expr)), name(name) { this->line = line; }

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
        ExprType expr_type() const override { return ExprType::GET; }
};

class SetExpr : public Expr {
    public:
        std::unique_ptr<Expr> object;
        std::unique_ptr<Expr> value;
        std::string name;

        SetExpr(std::unique_ptr<Expr> expr, std::unique_ptr<Expr> value, std::string name)
            : object(std::move(expr)), value(std::move(value)), name(name) {}

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
        ExprType expr_type() const override { return ExprType::SET; }
};

class ThisExpr : public Expr {
    public:
        std::string keyword;

        ThisExpr(std::string word, int line)
            : keyword(word) { this->line = line; }

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
        ExprType expr_type() const override { return ExprType::THIS; }
};

class SuperExpr : public Expr {
    public:
        std::string keyword;
        std::string method;

        SuperExpr(std::string keyword, std::string method, int line)
            : keyword(keyword), method(method) { this->line = line; }

        void accept(PrintVisitor& visitor) override;
        EvaluateData accept(EvaluateVisitor& visitor) override;
        ExprType expr_type() const override { return ExprType::SUPER; }
};

#endif