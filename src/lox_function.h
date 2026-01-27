#pragma once

#include "definitions.h"
#include "expressions/function_stmt.h"
#include "environment.h"

namespace clox {
    class interpreter_t;
    class lox_instance;

    class lox_function : public LoxCallable
    {
    public:
        lox_function (std::shared_ptr<function_stmt_t> declaration, std::shared_ptr<Environment> closure, bool isInitializer);

        virtual int arity (void) override;

        virtual env_var_t_ptr call (interpreter_t* interpreter, std::vector<env_var_t_ptr> arguments) override;
        std::shared_ptr<lox_function> bind(std::shared_ptr<lox_instance> instance);
    public:
        std::shared_ptr<function_stmt_t> m_declaration;

    private:
        std::shared_ptr<Environment> m_closure;
        bool m_isInitializer = false;
    };

} // namespace clox
