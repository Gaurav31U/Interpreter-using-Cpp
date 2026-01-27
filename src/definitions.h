#pragma once

#include <string>
#include <vector>
#include "expressions/stmt.h"

namespace clox {

class interpreter_t;

constexpr bool CLOX_DEBUG_OUTPUT = false;
constexpr bool CLOX_ENV_DEBUG_OUTPUT = false;

    enum class token_type_e {
        LEFT_PAREN,
        RIGHT_PAREN,
        LEFT_BRACE,
        RIGHT_BRACE,
        COMMA,
        DOT,
        MINUS,
        PLUS,
        SEMICOLON,
        SLASH,
        STAR,

        BANG,
        BANG_EQUAL,
        EQUAL,
        EQUAL_EQUAL,
        GREATER,
        GREATER_EQUAL,
        LESS,
        LESS_EQUAL,

        IDENTIFIER,
        STRING_TOKEN,
        NUMBER,

        AND_TOKEN,
        CLASS_TOKEN,
        ELSE_TOKEN,
        FALSE_TOKEN,
        FUN,
        FOR_TOKEN,
        IF_TOKEN,
        NIL_TOKEN,
        OR_TOKEN,
        PRINT_TOKEN,
        RETURN_TOKEN,
        SUPER_TOKEN,
        THIS_TOKEN,
        TRUE_TOKEN,
        VAR_TOKEN,
        WHILE_TOKEN,

        EOF_TOKEN
    };

    inline std::string token_type_e_toString (const token_type_e type) {
        switch (type) {
            case token_type_e::LEFT_PAREN:
                return "LEFT_PAREN";
            case token_type_e::RIGHT_PAREN:
                return "RIGHT_PAREN";
            case token_type_e::LEFT_BRACE:
                return "LEFT_BRACE";
            case token_type_e::RIGHT_BRACE:
                return "RIGHT_BRACE";
            case token_type_e::COMMA:
                return "COMMA";
            case token_type_e::DOT:
                return "DOT";
            case token_type_e::MINUS:
                return "MINUS";
            case token_type_e::PLUS:
                return "PLUS";
            case token_type_e::SEMICOLON:
                return "SEMICOLON";
            case token_type_e::SLASH:
                return "SLASH";
            case token_type_e::STAR:
                return "STAR";
    
            case token_type_e::BANG:
                return "BANG";
            case token_type_e::BANG_EQUAL:
                return "BANG_EQUAL";
            case token_type_e::EQUAL:
                return "EQUAL";
            case token_type_e::EQUAL_EQUAL:
                return "EQUAL_EQUAL";
            case token_type_e::GREATER:
                return "GREATER";
            case token_type_e::GREATER_EQUAL:
                return "GREATER_EQUAL";
            case token_type_e::LESS:
                return "LESS";
            case token_type_e::LESS_EQUAL:
                return "LESS_EQUAL";
    
            case token_type_e::IDENTIFIER:
                return "IDENTIFIER";
            case token_type_e::STRING_TOKEN:
                return "STRING";
            case token_type_e::NUMBER:
                return "NUMBER";
    
            case token_type_e::AND_TOKEN:
                return "AND";
            case token_type_e::CLASS_TOKEN:
                return "CLASS";
            case token_type_e::ELSE_TOKEN:
                return "ELSE";
            case token_type_e::FALSE_TOKEN:
                return "FALSE";
            case token_type_e::FUN:
                return "FUN";
            case token_type_e::FOR_TOKEN:
                return "FOR";
            case token_type_e::IF_TOKEN:
                return "IF";
            case token_type_e::NIL_TOKEN:
                return "NIL";
            case token_type_e::OR_TOKEN:
                return "OR";
            case token_type_e::PRINT_TOKEN:
                return "PRINT";
            case token_type_e::RETURN_TOKEN:
                return "RETURN";
            case token_type_e::SUPER_TOKEN:
                return "SUPER";
            case token_type_e::THIS_TOKEN:
                return "THIS";
            case token_type_e::TRUE_TOKEN:
                return "TRUE";
            case token_type_e::VAR_TOKEN:
                return "VAR";
            case token_type_e::WHILE_TOKEN:
                return "WHILE";
        
            case token_type_e::EOF_TOKEN:
                return "EOF";
            default:
                return "Unknown token_type_e (" + std::to_string(static_cast<int>(type)) + ")";
        }
    }

    using token_type_list_t = std::vector <token_type_e>;
    using statement_list_t = std::vector <std::shared_ptr<stmt_t>>;
    
    enum class error_code_t {
        OK = 0,
        UNKNOWN_COMMAND = 1,
        COMPILE_ERROR = 65,
        RUNTIME_ERROR = 70
    };


    enum class expr_t_e {
        IS_NIL,
        IS_STRING,
        IS_NUM,
        IS_BOOL,
        IS_CALLABLE,
        IS_CLASS,
        IS_INSTANCE,
        IS_THIS
    };

    class env_var_t {
    public:
        env_var_t (void) 
          : value ("nil")
          , type (expr_t_e::IS_NIL)
          {}
        env_var_t (std::string val, expr_t_e typ) 
          : value (val)
          , type (typ) {}
        virtual ~env_var_t() = default;
    public:
        std::string value = "nil";
        expr_t_e type = expr_t_e::IS_NIL;
    };
    using env_var_t_ptr = std::shared_ptr<env_var_t>;

    class LoxCallable : public env_var_t {
    public:
        LoxCallable (void)
          : env_var_t() {}
        LoxCallable (std::string val, expr_t_e typ)
          : env_var_t (val, typ) {}
        // virtual int arity (void) {return 0;};
        // virtual env_var_t_ptr call (interpreter_t* interpreter, std::vector<env_var_t> arguments) {return {std::make_shared<env_var_t>()};};
        virtual int arity (void) = 0;
        virtual env_var_t_ptr call (interpreter_t* interpreter, std::vector<env_var_t_ptr> arguments) = 0;
    };

    enum class FunctionType {
        NONE,
        FUNCTION,
        INITIALIZER,
        METHOD
    };

    enum class ClassType {
        NONE,
        CLASS,
        SUBCLASS
    };

} // namespace clox
