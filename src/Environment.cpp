#include "Environment.hpp"

#include "Interpreter.hpp"

namespace eval {

void Environment::define(const std::string& name, const Object& value) {
    _values[name] = value;
}

Object Environment::get(const Token& name) {
    if (_values.count(name.lexeme) > 0) {
        return _values.at(name.lexeme);
    }

    if (_enclosing != nullptr) {
        return _enclosing->get(name);
    }

    throw RuntimeError(name, "Undefined variable '" + name.lexeme + "'.");
}

Object Environment::getAt(int distance, const std::string& name) {
    auto& vals = ancestor(distance)->_values;
    if (vals.count(name) > 0) {
        return vals.at(name);
    }
    return nullptr;
}

Environment* Environment::ancestor(int distance) {
    Environment* environment = this;
    for (int i = 0; i < distance; ++i) {
        environment = environment->_enclosing.get();
    }
    return environment;
}

void Environment::assign(const Token& name, const Object& value) {
    if (_values.count(name.lexeme) > 0) {
        _values[name.lexeme] = value;
        return;
    }

    if (_enclosing != nullptr) {
        _enclosing->assign(name, value);
        return;
    }

    throw RuntimeError(name, "Undefined variable '" + name.lexeme + "'.");
}

void Environment::assignAt(int distance, const Token& name, const Object& value) {
    auto& vals = ancestor(distance)->_values;
    vals[name.lexeme] = value;
}

} // namespace eval
