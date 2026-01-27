#include "Resolver.hpp"

#include "Errors.hpp"
#include "Interpreter.hpp"

namespace eval {

struct ResolveExprVisitor {

    void operator()(const syntax::BinaryExpression& expr) {
        _resolver->resolve(expr.left);
        _resolver->resolve(expr.right);
    }

    void operator()(const syntax::CallExpression& expr) {
        _resolver->resolve(expr.callee);
        for (const auto& argument : expr.arguments) {
            _resolver->resolve(argument);
        }
    }

    void operator()(const syntax::GetExpression& expr) {
        _resolver->resolve(expr.object);
    }

    void operator()(const syntax::UnaryExpression& expr) {
        _resolver->resolve(expr.right);
    }

    void operator()(const syntax::LiteralExpression& expr) {
    }

    void operator()(const syntax::GroupingExpression& expr) {
        _resolver->resolve(expr.expression);
    }

    void operator()(const syntax::VariableExpression& expr) {
        const auto& scopes = _resolver->_scopes;
        if (!scopes.empty()) {
            auto it = scopes.back().find(expr.name.lexeme);
            if (it != scopes.back().end() && (it->second == false)) {
                errors::error(expr.name, "Can't read local variable in its own initializer.");
            }
        }

        _resolver->resolveLocal((syntax::Expression*)(&expr), expr.name);
    }

    void operator()(const syntax::AssignExpression& expr) {
        _resolver->resolve(expr.value);
        _resolver->resolveLocal((syntax::Expression*)(&expr), expr.name);
    }

    void operator()(const syntax::LogicalExpression& expr) {
        _resolver->resolve(expr.left);
        _resolver->resolve(expr.right);
    }

    void operator()(const syntax::SetExpression& expr) {
        _resolver->resolve(expr.value);
        _resolver->resolve(expr.object);
    }

    void operator()(const syntax::SuperExpression& expr) {
        if (_resolver->_currentClass == ClassType::NONE) {
            errors::error(expr.keyword, "Can't use 'super' outside of a class.");
        } else if (_resolver->_currentClass != ClassType::SUBCLASS) {
            errors::error(expr.keyword, "Can't use 'super' in a class with no superclass.");
        }
        _resolver->resolveLocal((syntax::Expression*)(&expr), expr.keyword);
    }

    void operator()(const syntax::ThisExpression& expr) {
        if (_resolver->_currentClass == ClassType::NONE) {
            errors::error(expr.keyword, "Can't use 'this' outside of a class.");
            return;
        }
        _resolver->resolveLocal((syntax::Expression*)(&expr), expr.keyword);
    }

    Resolver* _resolver;
};

struct ResolveStmtVisitor {
    void operator()(const syntax::PrintStatement& statement) {
        _resolver->resolve(statement.expression);
    }

    void operator()(const syntax::ClassStatement& statement) {
        ClassType enclosingClass = _resolver->_currentClass;
        _resolver->_currentClass = ClassType::CLASS;
        _resolver->declare(statement.name);
        _resolver->define(statement.name);

        if (statement.superclass != nullptr && statement.name.lexeme == statement.superclass->name.lexeme) {
            errors::error(statement.superclass->name, "A class can't inherit from itself.");
        }

        if (statement.superclass != nullptr) {
            _resolver->_currentClass = ClassType::SUBCLASS;
            _resolver->resolve(statement.superclass);
        }

        if (statement.superclass != nullptr) {
            _resolver->beginScope();
            _resolver->_scopes.back()["super"] = true;
        }

        _resolver->beginScope();
        _resolver->_scopes.back()["this"] = true;

        for (const auto& method : statement.methods) {
            FunctionType declaration = FunctionType::METHOD;
            if (method.name.lexeme == "init") {
                declaration = FunctionType::INITIALIZER;
            }
            _resolver->resolveFunction(method, declaration);
        }
        _resolver->endScope();

        if (statement.superclass != nullptr) {
            _resolver->endScope();
        }
        _resolver->_currentClass = enclosingClass;
    }

    void operator()(const syntax::ExprStatement& statement) {
        _resolver->resolve(statement.expression);
    }

    void operator()(const syntax::FunctionStatement& statement) {
        _resolver->declare(statement.name);
        _resolver->define(statement.name);
        _resolver->resolveFunction(statement, FunctionType::FUNCTION);
    }

    void operator()(const syntax::VarStatement& statement) {
        _resolver->declare(statement.name);
        if (statement.initializer != nullptr) {
            _resolver->resolve(statement.initializer);
        }
        _resolver->define(statement.name);
    }

    void operator()(const syntax::BlockStatement& statement) {
        _resolver->beginScope();
        _resolver->resolve(statement.statements);
        _resolver->endScope();
    }

    void operator()(const syntax::IfStatement& statement) {
        _resolver->resolve(statement.condition);
        _resolver->resolve(statement.thenBranch);
        if (statement.elseBranch != nullptr) {
            _resolver->resolve(statement.elseBranch);
        }
    }

    void operator()(const syntax::ReturnStatement& statement) {
        if (_resolver->_currentFunction == FunctionType::NONE) {
            errors::error(statement.keyword, "Can't return from top-level code.");
        }
        if (statement.value != nullptr) {
            if (_resolver->_currentFunction == FunctionType::INITIALIZER) {
                errors::error(statement.keyword, "Can't return a value from an initializer.");
            }
            _resolver->resolve(statement.value);
        }
    }

    void operator()(const syntax::WhileStatement& statement) {
        _resolver->resolve(statement.condition);
        _resolver->resolve(statement.body);
    }

    Resolver* _resolver;
};

void Resolver::declare(const Token& name) {
    if (_scopes.empty()) {
        return;
    }

    auto& scope = _scopes.back();
    if (scope.count(name.lexeme) > 0) {
        errors::error(name, "Already a variable with this name in this scope.");
    }
    scope[name.lexeme] = false;
}

void Resolver::define(const Token& name) {
    if (_scopes.empty()) {
        return;
    }

    auto& scope = _scopes.back();
    scope[name.lexeme] = true;
}

void Resolver::resolveLocal(syntax::Expression* expression, const Token& name) {
    auto it = _scopes.rbegin();
    size_t i = 0;
    while (it != _scopes.rend()) {
        if (it->count(name.lexeme) > 0) {
            _interpreter->resolve(expression, i);
            return;
        }
        ++it;
        ++i;
    }
}

void Resolver::resolveFunction(const syntax::FunctionStatement& function, FunctionType functionType) {
    FunctionType enclosingFunction = _currentFunction;
    _currentFunction = functionType;
    beginScope();
    for (const auto& param : function.params) {
        declare(param);
        define(param);
    }
    resolve(function.body);
    endScope();
    _currentFunction = enclosingFunction;
}

void Resolver::resolve(std::shared_ptr<syntax::VariableExpression> expression) {
    (ResolveExprVisitor{this})(*expression);
}

void Resolver::resolve(std::shared_ptr<syntax::Expression> expression) {
    std::visit(ResolveExprVisitor{this}, *expression);
}


void Resolver::resolve(std::shared_ptr<syntax::Statement> statement) {
    std::visit(ResolveStmtVisitor{this}, *statement);
}

void Resolver::resolve(const std::list<std::shared_ptr<syntax::Statement>>& statements) {
    for (const auto& stmt : statements) {
        resolve(stmt);
    }
}

void Resolver::resolve(const std::vector<std::shared_ptr<syntax::Statement>>& statements) {
    for (const auto& stmt : statements) {
        resolve(stmt);
    }
}

} // namespace eval