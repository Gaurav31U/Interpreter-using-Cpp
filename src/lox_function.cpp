#include "lox_function.h"
#include "interpreter.h"
#include "exception.h"

namespace clox {

    lox_function::lox_function (function_stmt_t declaration, std::shared_ptr<Environment> closure)
      : m_declaration (declaration)
      , m_closure (closure)
    {
        type = expr_t_e::IS_CALLABLE;
    }

    int lox_function::arity() {
        return m_declaration.m_params.size();
    }

    env_var_t_ptr lox_function::call (interpreter_t* interpreter, std::vector<env_var_t_ptr> arguments) 
    {
        std::shared_ptr<Environment> environment = std::make_shared<Environment>(m_closure);
        for (int i = 0; i < m_declaration.m_params.size(); ++i) {
            environment->define (m_declaration.m_params[i].m_lexeme, arguments[i]);
        }

        try {
            interpreter->executeBlock (m_declaration.m_body, environment);
        }
        catch (ReturnExc& e) {
            return e.m_value;
        }
        return std::make_shared<env_var_t>();
    }
    
} // namespace clox
