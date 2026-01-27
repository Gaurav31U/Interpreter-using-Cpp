#pragma once

#include <chrono>

#include "EvalTypes.hpp"
#include "Interpreter.hpp"

namespace eval {

class LoxInstance;

class Clock : public LoxCallable {
public:
    size_t arity() override {
        return 0;
    }

    Object call(Interpreter* interpreter, std::list<Object> arguments) override {
        auto now = std::chrono::system_clock::now();
        auto duration = now.time_since_epoch();
        double seconds = std::chrono::duration<double>(duration).count();
        return seconds;
    }

    std::string toString() override {
        return "<native fn>";
    }

};

class LoxFunction : public LoxCallable {
public:
    LoxFunction(const syntax::FunctionStatement& declaration, const std::shared_ptr<Environment>& closure, bool isInitializer) : _declaration(declaration), _closure(closure), _isInitializer(isInitializer) {}

    size_t arity() override {
        return _declaration.params.size();
    }

    Object call(Interpreter* interpreter, std::list<Object> arguments) override {
        std::shared_ptr<Environment> newEnv = std::make_shared<Environment>(_closure);
        auto paramsIt = _declaration.params.begin();
        auto argsIt = arguments.begin();
        while (paramsIt != _declaration.params.end() && argsIt != arguments.end()) {
            newEnv->define(paramsIt->lexeme, *argsIt);
            ++paramsIt;
            ++argsIt;
        }

        try {
            interpreter->executeBlock(_declaration.body, newEnv);
        } catch (Return returnValue) {
            if (_isInitializer) {
                return _closure->getAt(0, "this");
            }
            return returnValue.value;
        }

        if (_isInitializer) {
            return _closure->getAt(0, "this");
        }
        return nullptr;
    }

    std::shared_ptr<LoxFunction> bind(std::shared_ptr<LoxInstance> instance) {
        auto env = std::make_shared<Environment>(_closure);
        env->define("this", instance);
        return std::make_shared<LoxFunction>(_declaration, env, _isInitializer);
    }

    std::string toString() override {
        return "<fn " + _declaration.name.lexeme + ">";
    }
private:
    syntax::FunctionStatement _declaration;
    std::shared_ptr<Environment> _closure;
    bool _isInitializer;
};

} // namespace clock