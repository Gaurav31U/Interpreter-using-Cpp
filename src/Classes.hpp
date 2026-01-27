#pragma once

#include <string>
#include <unordered_map>

#include "EvalTypes.hpp"
#include "Functions.hpp"

namespace eval {

class Interpreter;

class LoxInstance;

class LoxClass : public LoxCallable, public std::enable_shared_from_this<LoxClass> {
public:

    static std::shared_ptr<LoxClass> create(const std::string& name, std::shared_ptr<LoxClass> superclass, const std::unordered_map<std::string, std::shared_ptr<LoxFunction>>& methods) {
        return std::make_shared<LoxClass>(name, superclass, methods);
    }

    std::shared_ptr<LoxClass> getLoxClass() {
        return shared_from_this();
    }

    Object call(Interpreter* interpreter, std::list<Object> arguments) override; 

    std::shared_ptr<LoxFunction> findMethod(const std::string& name);

    size_t arity() override;

    std::string toString() override {
        return _name;
    }

    LoxClass(const std::string& name, std::shared_ptr<LoxClass> superclass, const std::unordered_map<std::string, std::shared_ptr<LoxFunction>>& methods) : _name(name), _superclass(superclass), _methods(methods) {}

private:
    std::string _name;
    std::shared_ptr<LoxClass> _superclass;
    std::unordered_map<std::string, std::shared_ptr<LoxFunction>> _methods;
};

class LoxInstance : public std::enable_shared_from_this<LoxInstance> {
public:
    static std::shared_ptr<LoxInstance> create(std::shared_ptr<LoxClass> klass) {
        return std::make_shared<LoxInstance>(klass);
    }

    std::shared_ptr<LoxInstance> getLoxInstance() {
        return shared_from_this();
    }

    std::string toString() {
        return _klass->toString() + " instance";
    }

    Object get(const Token& name) {
        if (_fields.count(name.lexeme) > 0) {
            return _fields.at(name.lexeme);
        }

        auto method = _klass->findMethod(name.lexeme);
        if (method != nullptr) {
            return method->bind(getLoxInstance());
            // return method;
        }

        throw RuntimeError(name, "Undefined property '" + name.lexeme + "'.");
    }

    void set(const Token& name, const Object& value) {
        _fields[name.lexeme] = value;
    }

    LoxInstance(std::shared_ptr<LoxClass> klass) : _klass(klass) {}
private:
    std::shared_ptr<LoxClass> _klass;
    std::unordered_map<std::string, Object> _fields;
};

} // namespace