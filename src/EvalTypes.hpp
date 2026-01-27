#pragma once

#include <list>
#include <memory>
#include <string>
#include <variant>

#include "Tokens.hpp"

namespace eval {

class Interpreter;

class LoxCallable;
class LoxClass;
class LoxInstance;

using Object = std::variant<void*, bool, double, std::string, std::shared_ptr<LoxCallable>, std::shared_ptr<LoxClass>, std::shared_ptr<LoxInstance>>;

class LoxCallable {
public:
    virtual size_t arity() = 0;
    virtual Object call(Interpreter* interpreter, std::list<Object> arguments) = 0;
    virtual std::string toString() = 0;
};

struct RuntimeError : public std::runtime_error {
    RuntimeError(const Token token, const std::string& message) : std::runtime_error(message), token(token), message(message) {};
    Token token;
    std::string message;
};

struct Return : public std::runtime_error {
    const Object value;
    Return(Object val) : std::runtime_error(""), value(val) {};
};


} // namespace eval
