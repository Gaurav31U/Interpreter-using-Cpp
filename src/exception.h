#pragma once

#include <exception>
#include <iostream>
#include <string>
#include "token.h"

namespace clox {

class RuntimeError : public std::exception {
public:
    std::string m_message;
    token_t m_token;

public:
    // Constructor accepts a const char* that is used to set
    // the exception message
    RuntimeError(token_t token, std::string msg)
        : m_token (token)
        , m_message(msg)
    {
    }

    // Override the what() method to return our message
    const char* what() const throw()
    {
        return m_message.c_str();
    }
};

class ParseError : public std::exception {
public:
    // Constructor accepts a const char* that is used to set
    // the exception message
    ParseError()
    {
    }

    // Override the what() method to return our message
    const char* what() const throw()
    {
        return "Parse Error.";
    }
};

class ReturnExc : public std::exception {
    public:
        env_var_t_ptr m_value;
    
    public:
        // Constructor accepts a const char* that is used to set
        // the exception message
        ReturnExc(env_var_t_ptr value)
            : m_value (value)
        {
        }
    
        // Override the what() method to return our message
        const char* what() const throw()
        {
            auto val = m_value->value;
            std::string prv = "Return statement";
            return prv.c_str();
        }
    };
    
    
} // namespace clox
