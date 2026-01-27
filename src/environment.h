#pragma once

#include <map>
#include <string>
#include "expressions/expr.h"
#include "token.h"
#include "native_functions.h"

namespace clox {


class Environment
{
public:
    Environment (void);
    Environment (std::shared_ptr<Environment> enclosing);
    void define (const std::string& name, env_var_t_ptr var);
    void assign (const token_t& name, env_var_t_ptr var);
    void assignAt (size_t distance, token_t& name, env_var_t_ptr var);
    env_var_t_ptr get (token_t name);
    env_var_t_ptr getAt (size_t distance, token_t name);
    Environment* ancestor (size_t distance);
    void dump (void);
public:
    std::size_t m_nestlevel = 0;
    std::shared_ptr<Environment> m_enclosing = nullptr;
private:
    std::map<std::string, env_var_t_ptr> m_var_list;
    
};

} // namespace clox

