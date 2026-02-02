#include "lox_class.h"

namespace clox {

    lox_class::lox_class (std::string name)
      : env_var_t(name, expr_t_e::IS_CLASS)
      , m_name (name)
    {
        type = expr_t_e::IS_CLASS;
    }

    std::string lox_class::toString (void)
    {
        return m_name;
    }

} // namespace clox
