#include "environment.h"
#include "exception.h"
#include "lox_instance.h"
#include "lox_class.h"

namespace clox {

Environment::Environment()
  : m_enclosing (nullptr)
  , m_nestlevel (0)
{
    if (CLOX_ENV_DEBUG_OUTPUT) {
        std::cout << "New environment nestlevel " << m_nestlevel << "." << std::endl;
    }
}

Environment::Environment (std::shared_ptr<Environment> enclosing)
  : m_enclosing (enclosing)
  , m_nestlevel (enclosing->m_nestlevel + 1)
{
    if (CLOX_ENV_DEBUG_OUTPUT) {
        std::cout << "New environment nestlevel " << m_nestlevel << "." << std::endl;
    }
}

void Environment::define (const std::string& name, env_var_t_ptr var) {
    auto it = m_var_list.find (name);
    if (it != m_var_list.end()) {
        m_var_list[name] = var;
        if (CLOX_ENV_DEBUG_OUTPUT) std::cout << "Define again [" << name << "] in environment nestlevel " << m_nestlevel << "." << std::endl;
        return;
    }

    m_var_list.insert ({name, var});
    if (CLOX_ENV_DEBUG_OUTPUT) std::cout << "Define [" << name << "] in environment nestlevel " << m_nestlevel << "." << std::endl;
    if (CLOX_ENV_DEBUG_OUTPUT) std::cout << "Puts address [" << &(*(var)) << "]." << std::endl;
}

void Environment::assign (const token_t& name, env_var_t_ptr var) {
    auto it = m_var_list.find (name.m_lexeme);
    if (it != m_var_list.end()) {
        m_var_list[name.m_lexeme] = var;
        if (CLOX_ENV_DEBUG_OUTPUT) std::cout << "Reassign [" << name.m_lexeme << "] in environment nestlevel " << m_nestlevel << "." << std::endl;
        return;
    }
  
    if (m_enclosing != nullptr) {
        if (CLOX_ENV_DEBUG_OUTPUT) std::cout << "Reassign [" << name.m_lexeme << "] in parent from nestlevel " << m_nestlevel << "." << std::endl;
        m_enclosing->assign(name, var);
        return;
    }

    throw RuntimeError(name, "Undefined variable '" + name.m_lexeme + "'.");
}

void Environment::assignAt (size_t distance, token_t& name, env_var_t_ptr var) {
    ancestor(distance)->assign (name, var);
}

env_var_t_ptr Environment::get (token_t name) {
    auto it = m_var_list.find (name.m_lexeme);
    if (it != m_var_list.end()) {
        if (CLOX_ENV_DEBUG_OUTPUT) std::cout << "Get [" << name.m_lexeme << "] from environment nestlevel " << m_nestlevel << "." << std::endl;
        if (CLOX_ENV_DEBUG_OUTPUT) std::cout << "Returns address [" << &(*(it->second)) << "]." << std::endl;
        return it->second;
    }

    if (CLOX_ENV_DEBUG_OUTPUT) {std::cout << "Get [" << name.m_lexeme << "] from parent from environment nestlevel " << m_nestlevel << "." << std::endl;}
    if (m_enclosing != nullptr) return m_enclosing->get(name);

    throw RuntimeError(name, "Undefined variable '" + name.m_lexeme + "'.");
}

env_var_t_ptr Environment::getAt (size_t distance, token_t name) {
    return ancestor(distance)->get(name);
}

Environment* Environment::ancestor (size_t distance) {
    Environment* retval = this;
    for (size_t i = 0; i < distance; ++i) {
        retval = &*retval->m_enclosing;
    }
    return retval;
}

void Environment::dump() {
    std::cout << "Environment dump (" << m_nestlevel << ")" << std::endl;
    for (auto& v: m_var_list) {
        std::cout << "\t" << v.first << "(" << ")" << std::endl;
        // if (typeid(*(v.second)) == typeid(lox_instance)) {
        //     std::cout << "class instance)";
        //     lox_instance* c = dynamic_cast<lox_instance*>(&*v.second);
        //     if (c->m_klass != nullptr) {
        //         lox_class* k = c->m_klass;
        //         std::cout << ": " << c->m_klass->m_name << std::endl;
        //         // for (auto& m: c->m_klass->m_methods) {
        //         //     std::cout << "\t\t" << m.first << std::endl;
        //         // }
        //     }
        // }
        // else {
        //     std::cout << ")" << std::endl;
        // }
    }
    std::cout << "End Environment" << std::endl;
    if (m_enclosing != nullptr) {
        m_enclosing->dump();
    }
}

} // namespace clox
