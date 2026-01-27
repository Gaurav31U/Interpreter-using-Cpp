#include "lox_class.h"
#include "lox_instance.h"
#include "lox_function.h"
#include <iostream>

namespace clox {

    lox_class::lox_class (std::string name, lox_class* superclass, std::map<std::string, std::shared_ptr<lox_function>> methods)
      : LoxCallable (name, expr_t_e::IS_CLASS)
      , m_name (name)
      , m_methods (methods)
      , m_superclass (superclass)
    {
        type = expr_t_e::IS_CLASS;
    }

    std::string lox_class::toString (void)
    {
        return m_name;
    }

    int lox_class::arity()
    {
        std::shared_ptr<lox_function> initializer = findMethod ("init");
        if (initializer == nullptr) return 0;
        return initializer->arity();
    }

    env_var_t_ptr lox_class::call (interpreter_t* interpreter, std::vector<env_var_t_ptr> arguments)
    {
        // std::cout << "Call instantiate on lox class " << m_name << std::endl;
        std::shared_ptr<lox_instance> instance = std::make_shared<lox_instance>(this);
        std::shared_ptr<lox_function> initializer = findMethod ("init");
        if (initializer != nullptr) {
            initializer->bind (instance)->call (interpreter, arguments);
        }
        return instance;
    }

    std::shared_ptr<lox_function> lox_class::findMethod (std::string name)
    {
        auto m = m_methods.find (name);
        if (m != m_methods.end()) {
            return m->second;
        }
        if (m_superclass != nullptr) {
            return m_superclass->findMethod (name);
        }
        return nullptr;
    }

} // namespace clox
