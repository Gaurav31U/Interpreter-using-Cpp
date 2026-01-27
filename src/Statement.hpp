#pragma once
#include <memory>
#include <string>
#include <variant>
#include <list>
#include "Expression.hpp"

namespace syntax {

struct ExprStatement;
struct ClassStatement;
struct FunctionStatement;
struct PrintStatement;
struct VarStatement;
struct BlockStatement;
struct IfStatement;
struct ReturnStatement;
struct WhileStatement;

using Statement = std::variant<ExprStatement, ClassStatement, FunctionStatement, PrintStatement, VarStatement, BlockStatement, IfStatement, ReturnStatement, WhileStatement>;

struct ExprStatement {
    std::shared_ptr<Expression> expression;
};

struct ClassStatement {
    Token name;
    std::shared_ptr<VariableExpression> superclass;
    std::list<FunctionStatement> methods;
};

struct FunctionStatement {
    Token name;
    std::list<Token> params;
    std::list<std::shared_ptr<Statement>> body;
};

struct PrintStatement {
    std::shared_ptr<Expression> expression;
};

struct VarStatement {
    Token name;
    std::shared_ptr<Expression> initializer;
};

struct BlockStatement {
    std::list<std::shared_ptr<Statement>> statements;
};

struct IfStatement {
    std::shared_ptr<Expression> condition;
    std::shared_ptr<Statement> thenBranch;
    std::shared_ptr<Statement> elseBranch;
};

struct ReturnStatement {
    Token keyword;
    std::shared_ptr<Expression> value;
};

struct WhileStatement {
    std::shared_ptr<Expression> condition;
    std::shared_ptr<Statement> body;
};

} // namespace syntax
