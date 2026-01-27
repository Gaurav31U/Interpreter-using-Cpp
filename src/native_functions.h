#pragma once

#include "definitions.h"
#include <chrono>

namespace clox {
    class interpreter_t;

    class clock_fct : public LoxCallable
    {
    public:
        clock_fct (void) {
            type = expr_t_e::IS_CALLABLE;
        }
        virtual int arity (void) override {
            return 0;
        }

        virtual env_var_t_ptr call (interpreter_t* interpreter, std::vector<env_var_t_ptr> arguments) override;
    };

    class dump_fct : public LoxCallable
    {
    public:
        dump_fct (void) {
            type = expr_t_e::IS_CALLABLE;
        }
        virtual int arity (void) override {
            return 0;
        }

        virtual env_var_t_ptr call (interpreter_t* interpreter, std::vector<env_var_t_ptr> arguments) override;
    };

} // namespace clox
