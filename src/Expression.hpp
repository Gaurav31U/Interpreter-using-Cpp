#pragma once
#include <list>
#include <memory>
#include <string>
#include <variant>
#include "Tokens.hpp"

namespace syntax {

struct AssignExpression;
struct BinaryExpression;
struct CallExpression;
struct GetExpression;
struct UnaryExpression;
struct LiteralExpression;
struct GroupingExpression;
struct SetExpression;
struct SuperExpression;
struct ThisExpression;
struct VariableExpression;
struct LogicalExpression;

using Expression = std::variant<AssignExpression, BinaryExpression, CallExpression, GetExpression, UnaryExpression, LiteralExpression, GroupingExpression, SetExpression, SuperExpression, ThisExpression, VariableExpression, LogicalExpression>;

struct AssignExpression {
    Token name;
    std::shared_ptr<Expression> value;
};

struct BinaryExpression {
    std::shared_ptr<Expression> left;
    Token op;
    std::shared_ptr<Expression> right;
};

struct CallExpression {
    std::shared_ptr<Expression> callee;
    Token paren;
    std::list<std::shared_ptr<Expression>> arguments;
};

struct GetExpression {
    std::shared_ptr<Expression> object;
    Token name;
};

struct UnaryExpression {
    Token op;
    std::shared_ptr<Expression> right;
};

struct LiteralExpression {
    std::string lexeme;
    Literal value;
};

struct GroupingExpression {
    std::shared_ptr<Expression> expression;
};

struct SetExpression {
    std::shared_ptr<Expression> object;
    Token name;
    std::shared_ptr<Expression> value;
};

struct SuperExpression {
    Token keyword;
    Token method;
};

struct ThisExpression {
    Token keyword;
};

struct VariableExpression {
    Token name;
};

struct LogicalExpression {
    std::shared_ptr<Expression> left;
    Token op;
    std::shared_ptr<Expression> right;
};

} // namespace syntax
