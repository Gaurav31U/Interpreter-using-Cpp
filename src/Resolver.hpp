#pragma once

#include <list>
#include <memory>
#include <unordered_map>
#include <vector>

#include "EvalTypes.hpp"
#include "Expression.hpp"
#include "Statement.hpp"

namespace eval {

class Interpreter;

struct ResolveExprVisitor;
struct ResolveStmtVisitor;

enum class FunctionType {
    NONE,
    FUNCTION,
    INITIALIZER,
    METHOD
};

enum class ClassType {
    NONE,
    CLASS,
    SUBCLASS
};

class Resolver {
public:
    Resolver(Interpreter* interpreter) : _interpreter(interpreter) {};

    void resolve(const std::vector<std::shared_ptr<syntax::Statement>>& statements);
    void resolve(const std::list<std::shared_ptr<syntax::Statement>>& statements);

private:
    Interpreter* _interpreter;
    std::list<std::unordered_map<std::string, bool>> _scopes;
    FunctionType _currentFunction = FunctionType::NONE;
    ClassType _currentClass = ClassType::NONE;

    void beginScope() {
        _scopes.push_back(std::unordered_map<std::string, bool>());
    }

    void endScope() {
        _scopes.pop_back();
    }

    void declare(const Token& name);
    void define(const Token& name);
    void resolveLocal(syntax::Expression* expr, const Token& name);
    void resolveFunction(const syntax::FunctionStatement& function, FunctionType functionType);
    void resolve(std::shared_ptr<syntax::VariableExpression> expression);
    void resolve(std::shared_ptr<syntax::Expression> expression);
    void resolve(std::shared_ptr<syntax::Statement> statement);

    friend class ResolveExprVisitor;
    friend class ResolveStmtVisitor;

};

} // namespace eval