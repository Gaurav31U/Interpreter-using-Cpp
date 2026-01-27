#pragma once

#include <string>
#include "definitions.h"
#include "environment.h"

namespace clox
{
    class lox_class;

    class lox_instance : public env_var_t
    {
    public:
        lox_instance (lox_class* klass);
        std::string toString (void);
        env_var_t_ptr get (token_t name);
        void set (token_t name, env_var_t_ptr value);
        void print_fields (void);
    public:
        lox_class* m_klass = nullptr;
        std::map<std::string, env_var_t_ptr> m_fields;
    };

} // namespace clox
