#pragma once

#include "definitions.h"
#include "expressions/function_stmt.h"
#include "environment.h"

namespace clox {
    class interpreter_t;

    class lox_function : public LoxCallable
    {
    public:
        lox_function (function_stmt_t declaration, std::shared_ptr<Environment> closure);

        virtual int arity (void) override;

        virtual env_var_t_ptr call (interpreter_t* interpreter, std::vector<env_var_t_ptr> arguments) override;
    
    public:
        function_stmt_t m_declaration;

    private:
        std::shared_ptr<Environment> m_closure;
    };

} // namespace clox
