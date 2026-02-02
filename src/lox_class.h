#pragma once

#include <string>
#include "definitions.h"

namespace clox {

    class lox_class : public env_var_t
    {
    public:
        lox_class (std::string name);
        
        std::string toString (void);


    public:
        std::string m_name;
    };

} // namespace clox
