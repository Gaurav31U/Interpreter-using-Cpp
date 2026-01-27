#include "Classes.hpp"

namespace eval {

Object LoxClass::call(Interpreter* interpreter, std::list<Object> arguments) {
    auto instance = LoxInstance::create(getLoxClass());
    std::shared_ptr<LoxFunction> initializer = findMethod("init");
    if (initializer != nullptr) {
        initializer->bind(instance->getLoxInstance())->call(interpreter, arguments);
    }
    return instance;
}

std::shared_ptr<LoxFunction> LoxClass::findMethod(const std::string& name) {
    auto it = _methods.find(name);
    if (it != _methods.end()) {
        return it->second;
    }

    if (_superclass != nullptr) {
        return _superclass->findMethod(name);
    }
    return nullptr;
}

size_t LoxClass::arity() {
    auto initializer = findMethod("init");
    if (initializer == nullptr) {
        return 0;
    }
    return initializer->arity();
}

} // namespace eval