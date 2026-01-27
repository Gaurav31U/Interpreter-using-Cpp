#include "Interpreter.hpp"

#include <iostream>
#include <unordered_set>

#include "Classes.hpp"
#include "Errors.hpp"
#include "Functions.hpp"
#include "PrintVisitor.hpp"
#include "Resolver.hpp"

namespace eval {

Interpreter::Interpreter() {
    auto cl = std::make_shared<Clock>();
    _globals->define("clock", cl);
}

static const std::unordered_set<TokenType> NUMBER_BINARY_OPS = {TokenType::MINUS, TokenType::STAR, TokenType::SLASH, TokenType::GREATER, TokenType::GREATER_EQUAL, TokenType::LESS, TokenType::LESS_EQUAL};

struct LiteralToObjectVisitor {
    Object operator()(void* ptr) {
        return ptr;
    }
    Object operator()(double num) {
        return num;
    }
    Object operator()(bool b) {
        return b;
    }
    Object operator()(const std::string& c) {
        return c;
    }
};

struct PrintObjectVisitor {
    void operator()(void* ptr) {
        std::cout << "nil";
    }
    void operator()(double num) {
        if (num > 1e6) {
            std::stringstream ss;
            ss << std::fixed << num;
            std::string result = ss.str();
            while (result.back() == '0' || result.back() == '.') {
                result.pop_back();
            }
            std::cout << result;
        } else {
            std::cout << num;
        }
    }
    void operator()(bool b) {
        std::cout << (b ? "true" : "false");
    }
    void operator()(const std::string& c) {
        std::cout << c;
    }
    void operator()(const std::shared_ptr<LoxCallable>& func) {
        std::cout << func->toString();
    }
    void operator()(const std::shared_ptr<LoxClass>& klass) {
        std::cout << klass->toString();
    }
    void operator()(const std::shared_ptr<LoxInstance>& instance) {
        std::cout << instance->toString();
    }
};

void printObject(const Object& o) {
    std::visit(PrintObjectVisitor{}, o);
}

struct CallableObjectVisitor {
    LoxCallable* operator()(void* ptr) {
        return nullptr;
    }
    LoxCallable* operator()(double num) {
        return nullptr;
    }
    LoxCallable* operator()(bool b) {
        return nullptr;
    }
    LoxCallable* operator()(const std::string& c) {
        return nullptr;
    }
    LoxCallable* operator()(const std::shared_ptr<LoxCallable>& func) {
        return func.get();
    }
    LoxCallable* operator()(const std::shared_ptr<LoxClass>& klass) {
        return (LoxCallable*)(klass.get());
    }
    LoxCallable* operator()(const std::shared_ptr<LoxInstance>& instance) {
        return nullptr;
    }
};

LoxCallable* getCallable(const Object& o) {
    return std::visit(CallableObjectVisitor{}, o);
}

struct TruthVisitor {
    bool operator()(void* ptr) {
        return false;
    }
    bool operator()(double num) {
        return true;
    }
    bool operator()(bool b) {
        return b;
    }
    bool operator()(const std::string& c) {
        return true;
    }
    bool operator()(const std::shared_ptr<LoxCallable>& func) {
        return true;
    }
    bool operator()(const std::shared_ptr<LoxClass>& klass) {
        return true;
    }
    bool operator()(const std::shared_ptr<LoxInstance>& instance) {
        return true;
    }
};

struct ExprInterpreter {
    Object operator()(const syntax::BinaryExpression& expr);
    Object operator()(const syntax::CallExpression& expr);
    Object operator()(const syntax::GetExpression& expr);
    Object operator()(const syntax::UnaryExpression& expr);
    Object operator()(const syntax::LiteralExpression& expr);
    Object operator()(const syntax::GroupingExpression& expr);
    Object operator()(const syntax::VariableExpression& expr);
    Object operator()(const syntax::AssignExpression& expr);
    Object operator()(const syntax::LogicalExpression& expr);
    Object operator()(const syntax::SetExpression& expr);
    Object operator()(const syntax::SuperExpression& expr);
    Object operator()(const syntax::ThisExpression& expr);

    Interpreter* _interpreter;
};

Object ExprInterpreter::operator()(const syntax::BinaryExpression& expr) {
    Object left = std::visit(*this, *expr.left);
    Object right = std::visit(*this, *expr.right);

    if (expr.op.type == TokenType::EQUAL_EQUAL) {
        return left == right;
    } else if (expr.op.type == TokenType::BANG_EQUAL) {
        return left != right;
    }

    double* leftDouble = std::get_if<double>(&left);
    double* rightDouble = std::get_if<double>(&right);
    if (leftDouble != nullptr && rightDouble != nullptr) {
        switch (expr.op.type) {
            case TokenType::GREATER:
                return *leftDouble > *rightDouble;
            case TokenType::GREATER_EQUAL:
                return *leftDouble >= *rightDouble;
            case TokenType::LESS:
                return *leftDouble < *rightDouble;
            case TokenType::LESS_EQUAL:
                return *leftDouble <= *rightDouble;
            case TokenType::PLUS:
                return *leftDouble + *rightDouble;
            case TokenType::MINUS:
                return *leftDouble - *rightDouble;
            case TokenType::STAR:
                return *leftDouble * *rightDouble;
            case TokenType::SLASH:
                return *leftDouble / *rightDouble;
            default:
                throw std::runtime_error("Panic! Impossible operator for two numbers: " + expr.op.lexeme);
        }
    } else if (NUMBER_BINARY_OPS.count(expr.op.type) > 0) {
        throw RuntimeError(expr.op, "Operands must be numbers.");
    }

    if (expr.op.type == TokenType::PLUS) {
        std::string* leftString = std::get_if<std::string>(&left);
        std::string* rightString = std::get_if<std::string>(&right);
        if (leftString != nullptr && rightString != nullptr) {
            return *leftString + *rightString;
        }
        throw RuntimeError(expr.op, "Operands must be two numbers or two strings.");
    }
    throw std::runtime_error("Panic! Invalid binary expression");
}

Object ExprInterpreter::operator()(const syntax::CallExpression& expr) {
    Object callee = std::visit(*this, *expr.callee);
    std::list<Object> arguments;
    for (const auto& argument : expr.arguments) {
        arguments.push_back(std::visit(*this, *argument));
    }

    LoxCallable* func = getCallable(callee);
    if (func != nullptr) {
        size_t arity = func->arity();
        if (arguments.size() != arity) {
            throw RuntimeError(expr.paren, "Expected " + std::to_string(arity) + " arguments but got " + std::to_string(arguments.size()) + ".");
        }
        return func->call(_interpreter, arguments);
    } else {
        throw RuntimeError(expr.paren, "Can only call functions and classes.");
    }
}

Object ExprInterpreter::operator()(const syntax::GetExpression& expr) {
    Object object = std::visit(*this, *expr.object);
    std::shared_ptr<LoxInstance>* instance = std::get_if<std::shared_ptr<LoxInstance>>(&object);
    if (instance != nullptr) {
        return (*instance)->get(expr.name);
    }

    throw RuntimeError(expr.name, "Only instances have properties.");
}

Object ExprInterpreter::operator()(const syntax::UnaryExpression& expr) {
    Object o = std::visit(*this, *expr.right);
    if (expr.op.type == TokenType::MINUS) {
        double* oVal = std::get_if<double>(&o);
        if (oVal != nullptr) {
            return -1.0 * (*oVal);
        } else {
            throw (RuntimeError{expr.op, "Operand must be a number."});
        }
    } else if (expr.op.type == TokenType::BANG) {
        bool bVal = std::visit(TruthVisitor{}, o);
        return !bVal;
    }
    throw std::runtime_error("Panic! Impossible use of neither MINUS or BANG with unary: " + expr.op.lexeme);
}

Object ExprInterpreter::operator()(const syntax::LiteralExpression& expr) {
    return std::visit(LiteralToObjectVisitor{}, expr.value);
}

Object ExprInterpreter::operator()(const syntax::GroupingExpression& expr) {
    return std::visit(*this, *expr.expression);
}

Object ExprInterpreter::operator()(const syntax::VariableExpression& expr) {
    // return _interpreter->_env->get(expr.name);
    return _interpreter->lookUpVariable(expr.name, (syntax::Expression*)(&expr));
}

Object ExprInterpreter::operator()(const syntax::AssignExpression& expr) {
    Object value = std::visit(*this, *expr.value);

    auto it = _interpreter->_locals.find((syntax::Expression*)(&expr));
    if (it != _interpreter->_locals.end()) {
        _interpreter->_env->assignAt(it->second, expr.name, value);
    } else {
        _interpreter->_globals->assign(expr.name, value);
    }
    // _interpreter->_env->assign(expr.name, value);
    return value;
}

Object ExprInterpreter::operator()(const syntax::LogicalExpression& expr) {
    Object value = std::visit(*this, *expr.left);
    bool result = std::visit(TruthVisitor{}, value);
    if (expr.op.type == TokenType::OR) {
        if (result) {
            return value;
        } else {
            return std::visit(*this, *expr.right);
        }
    } else {
        if (!result) {
            return value;
        } else {
            return std::visit(*this, *expr.right);
        }
    }
}

Object ExprInterpreter::operator()(const syntax::SetExpression& expr) {
    Object object = std::visit(*this, *expr.object);
    std::shared_ptr<LoxInstance>* instance = std::get_if<std::shared_ptr<LoxInstance>>(&object);
    if (instance != nullptr) {
        Object value = std::visit(*this, *expr.value);
        (*instance)->set(expr.name, value);
        return value;
    }

    throw RuntimeError(expr.name, "Only instances have fields.");
}

Object ExprInterpreter::operator()(const syntax::SuperExpression& expr) {
    int distance = _interpreter->_locals.at((syntax::Expression*)(&expr));
    auto superclass = std::get<std::shared_ptr<LoxClass>>(_interpreter->_env->getAt(distance, "super"));
    auto object = std::get<std::shared_ptr<LoxInstance>>(_interpreter->_env->getAt(distance - 1, "this"));
    auto method = superclass->findMethod(expr.method.lexeme);

    if (method == nullptr) {
        throw RuntimeError(expr.method, "Undefined property '" + expr.method.lexeme + "'.");
    }
    return method->bind(object);
}

Object ExprInterpreter::operator()(const syntax::ThisExpression& expr) {
    return _interpreter->lookUpVariable(expr.keyword, (syntax::Expression*)(&expr));
}


struct StatementInterpreter {
    void operator()(const syntax::PrintStatement& statement);
    void operator()(const syntax::ClassStatement& statement);
    void operator()(const syntax::ExprStatement& statement);
    void operator()(const syntax::FunctionStatement& statement);
    void operator()(const syntax::VarStatement& statement);
    void operator()(const syntax::BlockStatement& statement);
    void operator()(const syntax::IfStatement& statement);
    void operator()(const syntax::ReturnStatement& statement);
    void operator()(const syntax::WhileStatement& statement);

    void executeBlock(const std::list<std::shared_ptr<syntax::Statement>>& statements, std::shared_ptr<Environment> env);

    Interpreter* _interpreter;
};

void StatementInterpreter::operator()(const syntax::PrintStatement& statement) {
    Object o = std::visit(ExprInterpreter{_interpreter}, *statement.expression);
    printObject(o);
    std::cout << std::endl;
}

void StatementInterpreter::operator()(const syntax::ClassStatement& statement) {
    Object superclass = nullptr;
    if (statement.superclass != nullptr) {
        superclass = (ExprInterpreter{_interpreter})(*statement.superclass);
        if (!std::holds_alternative<std::shared_ptr<LoxClass>>(superclass)) {
            throw RuntimeError(statement.superclass->name, "Superclass must be a class.");
        }
    }

    _interpreter->_env->define(statement.name.lexeme, nullptr);

    if (statement.superclass != nullptr) {
        _interpreter->_env = std::make_shared<Environment>(_interpreter->_env);
        _interpreter->_env->define("super", superclass);
    }

    std::unordered_map<std::string, std::shared_ptr<LoxFunction>> methods;
    for (const auto& method : statement.methods) {
        methods[method.name.lexeme] = std::make_shared<LoxFunction>(method, _interpreter->_env, method.name.lexeme == "init");
    }
    std::shared_ptr<LoxClass> sup = nullptr;
    if (statement.superclass != nullptr) {
        sup = std::get<std::shared_ptr<LoxClass>>(superclass);
    }
    auto klass = std::make_shared<LoxClass>(statement.name.lexeme, sup, methods);

    if (statement.superclass != nullptr) {
        _interpreter->_env = _interpreter->_env->getEnclosing();
    }

    _interpreter->_env->assign(statement.name, klass);
}

void StatementInterpreter::operator()(const syntax::ExprStatement& statement) {
    std::visit(ExprInterpreter{_interpreter}, *statement.expression);
}

void StatementInterpreter::operator()(const syntax::FunctionStatement& statement) {
    auto func = std::make_shared<LoxFunction>(statement, _interpreter->_env, false);
    _interpreter->_env->define(statement.name.lexeme, func);
}

void StatementInterpreter::operator()(const syntax::VarStatement& statement) {
    Object value = nullptr;
    if (statement.initializer != nullptr) {
        value = std::visit(ExprInterpreter{_interpreter}, *statement.initializer);
    }

    _interpreter->_env->define(statement.name.lexeme, value);
}

void StatementInterpreter::operator()(const syntax::IfStatement& statement) {
    auto conditionResult = std::visit(ExprInterpreter{_interpreter}, *statement.condition);
    bool result = std::visit(TruthVisitor{}, conditionResult);
    if (result) {
        std::visit(*this, *statement.thenBranch);
    } else if (statement.elseBranch != nullptr) {
        std::visit(*this, *statement.elseBranch);
    }
}

void StatementInterpreter::operator()(const syntax::ReturnStatement& statement) {
    Object value = nullptr;
    if (statement.value != nullptr) {
        value = std::visit(ExprInterpreter{_interpreter}, *statement.value);
    }
    throw Return(value);
}

void StatementInterpreter::operator()(const syntax::WhileStatement& statement) {
    ExprInterpreter exprInterpreter{_interpreter};
    TruthVisitor truthVisitor;
    Object exprResult = std::visit(exprInterpreter, *statement.condition);
    bool exprTrue = std::visit(truthVisitor, exprResult);
    while (exprTrue) {
        std::visit(*this, *statement.body);
        exprResult = std::visit(exprInterpreter, *statement.condition);
        exprTrue = std::visit(truthVisitor, exprResult);
    }
}

void StatementInterpreter::executeBlock(const std::list<std::shared_ptr<syntax::Statement>>& statements, std::shared_ptr<Environment> env) {
    auto previous = _interpreter->_env;
    _interpreter->_env = env;
    try {
        for (const auto& statement : statements) {
            std::visit(*this, *statement);
        }
    } catch (const Return& e) {
        _interpreter->_env = previous;
        throw;
    }
    _interpreter->_env = previous;
}

void StatementInterpreter::operator()(const syntax::BlockStatement& statement) {
    executeBlock(statement.statements, std::make_shared<Environment>(_interpreter->_env));
}

void Interpreter::executeBlock(const std::list<std::shared_ptr<syntax::Statement>>& statements, std::shared_ptr<Environment> env) {
    StatementInterpreter{this}.executeBlock(statements, env);
}

void Interpreter::resolve(syntax::Expression* expression, int index) {
    _locals[expression] = index;
}

Object Interpreter::lookUpVariable(const Token& name, syntax::Expression* expr) {
    auto it = _locals.find(expr);
    if (it != _locals.end()) {
        return _env->getAt(it->second, name.lexeme);
    } else {
        return _globals->get(name);
    }
}

void Interpreter::interpret(const std::vector<std::shared_ptr<syntax::Statement>>& statements) {
    try {
        for (const auto& statement : statements) {
            if (statement != nullptr) {
                std::visit(StatementInterpreter{this}, *statement);
            }
        }
    } catch (RuntimeError error) {
        errors::runtimeError(error);
    }
}

} // namespace eval