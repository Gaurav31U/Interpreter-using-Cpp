#pragma once

#include <memory>
#include <unordered_map>

#include "EvalTypes.hpp"
#include "Tokens.hpp"

namespace eval {

class Environment {
public:
    Environment() {};
    Environment(const std::shared_ptr<Environment>& enclosing) : _enclosing(enclosing) {};
    void define(const std::string& name, const Object& value);
    Object get(const Token& name);
    Object getAt(int distance, const std::string& name);
    void assign(const Token& name, const Object& value);
    void assignAt(int distance, const Token& name, const Object& value);

    std::shared_ptr<Environment> getEnclosing() {
        return _enclosing;
    }
private:
    std::unordered_map<std::string, Object> _values;
    std::shared_ptr<Environment> _enclosing = nullptr;

    Environment* ancestor(int distance);
};

} // namespace eval