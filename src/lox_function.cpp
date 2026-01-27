#include "lox_function.h"
#include "lox_instance.h"
#include "interpreter.h"
#include "exception.h"

namespace clox {

    lox_function::lox_function (std::shared_ptr<function_stmt_t> declaration, std::shared_ptr<Environment> closure, bool isInitializer)
      : m_declaration (declaration)
      , m_closure (closure)
      , m_isInitializer (isInitializer)
    {
        type = expr_t_e::IS_CALLABLE;
    }

    int lox_function::arity() {
        return m_declaration->m_params.size();
    }

    env_var_t_ptr lox_function::call (interpreter_t* interpreter, std::vector<env_var_t_ptr> arguments) 
    {
        std::shared_ptr<Environment> environment = std::make_shared<Environment>(m_closure);
        for (int i = 0; i < m_declaration->m_params.size(); ++i) {
            environment->define (m_declaration->m_params[i].m_lexeme, arguments[i]);
        }

        try {
            interpreter->executeBlock (m_declaration->m_body, environment);
        }
        catch (ReturnExc& e) {
            if (m_isInitializer) return m_closure->getAt (0, token_t {token_type_e::THIS_TOKEN, "this", "this", 0});
            return e.m_value;
        }
        if (m_isInitializer) return m_closure->getAt (0, token_t {token_type_e::THIS_TOKEN, "this", "this", 0});
        return std::make_shared<env_var_t>();
    }

    std::shared_ptr<lox_function> lox_function::bind(std::shared_ptr<lox_instance> instance)
    {
        std::shared_ptr<Environment> environment = std::make_shared<Environment>(m_closure);
        environment->define ("this", instance);
        return std::make_shared<lox_function> (m_declaration, environment, m_isInitializer);
    }

} // namespace clox
