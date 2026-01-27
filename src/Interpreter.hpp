#pragma once

#include <exception>
#include <list>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

#include "EvalTypes.hpp"
#include "Environment.hpp"
#include "Expression.hpp"
#include "Statement.hpp"

namespace eval {

void printObject(const Object& o);

struct ExprInterpreter;
struct StatementInterpreter;

class Interpreter {
public:
    Interpreter();
    void interpret(const std::vector<std::shared_ptr<syntax::Statement>>& statements);
    void resolve(syntax::Expression* expression, int index);

    std::shared_ptr<Environment> getGlobals() { return _globals; }
    void executeBlock(const std::list<std::shared_ptr<syntax::Statement>>& statements, std::shared_ptr<Environment> env);

private:
    std::shared_ptr<Environment> _globals = std::make_shared<Environment>();
    std::shared_ptr<Environment> _env = _globals;
    std::unordered_map<syntax::Expression*, int> _locals;

    void assign(Token name, Object value);
    Object lookUpVariable(const Token& name, syntax::Expression* expr);

    friend class ExprInterpreter;
    friend class StatementInterpreter;
};

} // namespace eval
