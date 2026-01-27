#pragma once

#include <string>
#include "definitions.h"
#include "environment.h"

namespace clox
{
    class lox_function;
    class lox_class : public LoxCallable
    {
    public:
        lox_class (std::string name, lox_class* superclass, std::map<std::string, std::shared_ptr<lox_function>> methods);

        std::string toString (void);
        virtual int arity (void) override;
        virtual env_var_t_ptr call (interpreter_t* interpreter, std::vector<env_var_t_ptr> arguments) override;
        std::shared_ptr<lox_function> findMethod (std::string name);

    public:
        std::string m_name;
        std::map<std::string, std::shared_ptr<lox_function>> m_methods;
        lox_class* m_superclass = nullptr;
    };

} // namespace clox
