#include "lox_instance.h"
#include "lox_class.h"
#include "exception.h"
#include "lox_function.h"

namespace clox {

    lox_instance::lox_instance (lox_class* klass)
      : m_klass (klass)
    {
        type = expr_t_e::IS_INSTANCE;
        value = m_klass->m_name + " instance";
        // std::cout << "===> Creating instance " << value << std::endl;
        // std::cout << "this [" << this << "]" << std::endl;
    }

    std::string lox_instance::toString (void)
    {
        return m_klass->m_name + " instance";
    }

    env_var_t_ptr lox_instance::get (token_t name)
    {
        auto f = m_fields.find (name.m_lexeme);
        if (f != m_fields.end()) {
            return f->second;
        }
        std::shared_ptr<lox_function> method = m_klass->findMethod (name.m_lexeme);
        if (method != nullptr) {
            return method->bind (std::make_shared<lox_instance>(*this));
        }
        throw RuntimeError(name,  "Undefined property '" + name.m_lexeme + "'.");
    }

    void lox_instance::set (token_t name, env_var_t_ptr value)
    {
        // std::cout << "inserting [" << name.m_lexeme << "] into instance (" << m_nrof_fields << ")" << std::endl;
        // std::cout << "this [" << this << "]" << std::endl;
        // print_fields();
        // m_fields.insert ({name.m_lexeme, value});
        m_fields[name.m_lexeme] = value;
        // print_fields();
    }

    void lox_instance::print_fields()
    {
        std::cout << "Instance fields: " << std::endl;
        for (auto& f: m_fields) {
            std::cout << "\t" << f.first << std::endl;
        }
        std::cout << "End instance fields" << std::endl;
    }
} // namespace clox
