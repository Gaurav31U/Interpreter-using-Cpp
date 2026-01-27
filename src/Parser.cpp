#include "parser.h"
#include <iostream>
#include <memory>
#include "exception.h"
#include "expressions/assign.h"
#include "expressions/binary.h"
#include "expressions/call.h"
#include "expressions/get.h"
#include "expressions/grouping.h"
#include "expressions/literal.h"
#include "expressions/logical.h"
#include "expressions/set.h"
#include "expressions/super.h"
#include "expressions/this.h"
#include "expressions/unary.h"
#include "expressions/variable.h"
#include "expressions/block_stmt.h"
#include "expressions/class_stmt.h"
#include "expressions/expr_stmt.h"
#include "expressions/function_stmt.h"
#include "expressions/if_stmt.h"
#include "expressions/print_stmt.h"
#include "expressions/return_stmt.h"
#include "expressions/var_stmt.h"
#include "expressions/while_stmt.h"
#include "utils.h"

namespace clox {

    parser_t::parser_t (tokenlist_t tokens)
      : m_tokens (tokens)
    {
    }

    
    statement_list_t parser_t::parse() {
        statement_list_t program;
        while (!isAtEnd()) {
            program.emplace_back (parse_declaration());
        }
        return program;
    }

    error_code_t parser_t::getLastError (void)
    {
        return m_last_error;
    }

    bool parser_t::match (token_type_list_t types) {
        for (auto t: types) {
            if (check (t)) {
                advance();
                return true;
            }
        }
        return false;
    }

    token_t parser_t::consume (token_type_e type, const std::string& message) {
        if (check (type)) return advance();
        m_last_error = error_code_t::COMPILE_ERROR;
        std::string errmsg = parse_error (peek(), message);
        std::cerr << errmsg << std::endl;
        throw ParseError();
    }

    void parser_t::synchronize() {
        // std::cout << "synchronizing..." << std::endl;
        advance();

        while (!isAtEnd()) {
          if (previous().m_type == token_type_e::SEMICOLON) return;
    
          switch (peek().m_type) {
            case token_type_e::CLASS_TOKEN:
            case token_type_e::FUN:
            case token_type_e::VAR_TOKEN:
            case token_type_e::FOR_TOKEN:
            case token_type_e::IF_TOKEN:
            case token_type_e::WHILE_TOKEN:
            case token_type_e::PRINT_TOKEN:
            case token_type_e::RETURN_TOKEN:
              return;
          }
    
          advance();
        }
    }

    bool parser_t::isAtEnd() {
        return peek().m_type == token_type_e::EOF_TOKEN;
    }

    token_t parser_t::advance (void) {
        if (!isAtEnd()) m_current += 1;
        return previous();
    }

    token_t parser_t::peek() {
        return m_tokens[m_current];
    }

    token_t parser_t::previous() {
        return m_tokens[m_current - 1];
    }

    bool parser_t::check (token_type_e type) {
        if (isAtEnd()) return false;
        return peek().m_type == type;
    }

    stmt_t_ptr parser_t::parse_statement() {
        if (match ({token_type_e::FOR_TOKEN})) return parse_for_statement();
        if (match ({token_type_e::IF_TOKEN})) return parse_if_statement();
        if (match ({token_type_e::WHILE_TOKEN})) return parse_while_statement();
        if (match ({token_type_e::RETURN_TOKEN})) return parse_return_statement();
        if (match ({token_type_e::PRINT_TOKEN})) return parse_print_statement();
        if (match ({token_type_e::LEFT_BRACE})) return std::make_shared<block_stmt_t>(parse_block_statement());

        return parse_expression_statement();
    }

    stmt_t_ptr parser_t::parse_print_statement() {
        expr_t_ptr value = parse_expression();
        consume (token_type_e::SEMICOLON, "Expect ';' after value.");
        return std::make_shared<print_stmt_t> (value);
    }

    stmt_t_ptr parser_t::parse_expression_statement() {
        expr_t_ptr value = parse_expression();
        consume (token_type_e::SEMICOLON, "Expect ';' after expression.");
        return std::make_shared<expr_stmt_t> (value);
    }

    stmt_t_ptr parser_t::parse_declaration() {
        try {
            if (match ({token_type_e::CLASS_TOKEN})) return parse_class_declaration();
            if (match ({token_type_e::FUN})) return parse_function("function");
            if (match ({token_type_e::VAR_TOKEN})) return parse_var_declaration();
            return parse_statement();
        }
        catch (const ParseError& e) {
            synchronize();
            return nullptr;
        }
    }

    stmt_t_ptr parser_t::parse_class_declaration() {
        token_t name = consume (token_type_e::IDENTIFIER, "Expect class name.");
        std::shared_ptr<variable_t> superclass = nullptr;
        if (match ({token_type_e::LESS})) {
            consume (token_type_e::IDENTIFIER, "Expect superclass name.");
            superclass = std::make_shared<variable_t>(previous());
        }
        consume (token_type_e::LEFT_BRACE, "Expect '{' before class body.");
        std::vector<function_stmt_ptr> methods;
        while (!check (token_type_e::RIGHT_BRACE) && !isAtEnd()) {
            methods.emplace_back (parse_function("method"));
        }
        consume (token_type_e::RIGHT_BRACE, "Expect '}' after class body.");
        return std::make_shared<class_stmt_t>(name, superclass, methods);
    }

    stmt_t_ptr parser_t::parse_var_declaration() {
        token_t name = consume(token_type_e::IDENTIFIER, "Expect variable name.");
        expr_t_ptr initializer = nullptr;
        if (match ({token_type_e::EQUAL})) {
            initializer = parse_expression();
        }

        consume(token_type_e::SEMICOLON, "Expect ';' after variable declaration.");
        return std::make_shared<var_stmt_t> (name, initializer);
    }

    std::vector<stmt_t_ptr> parser_t::parse_block_statement (void) {
        std::vector<stmt_t_ptr> block;

        while (!check(token_type_e::RIGHT_BRACE) && !isAtEnd()) {
            block.emplace_back (parse_declaration());
        }
    
        consume(token_type_e::RIGHT_BRACE, "Expect '}' after block.");
        return block;
    }

    function_stmt_ptr parser_t::parse_function(std::string kind) {
        token_t name = consume (token_type_e::IDENTIFIER, "Expect " + kind + " name.");
        consume (token_type_e::LEFT_PAREN, "Expect '(' after " + kind + " name.");
        std::vector<token_t> parameters;
        if (!check (token_type_e::RIGHT_PAREN)) {
            do {
                if (parameters.size() >= 255) {
                    auto errmsg = parse_error(peek(), "Can't have more than 255 parameters.");
                    std::cerr << errmsg << std::endl;
                    throw ParseError();
                }
                parameters.emplace_back (consume (token_type_e::IDENTIFIER, "Expect parameter name."));
            }
            while (match ({token_type_e::COMMA}));
        }
        consume (token_type_e::RIGHT_PAREN, "Expect ')' after parameters.");
        consume (token_type_e::LEFT_BRACE, "Expect '{' before " + kind + " body.");
        auto body = parse_block_statement();
        return std::make_shared<function_stmt_t>(name, parameters, body);
    }

    stmt_t_ptr parser_t::parse_for_statement() {
        consume (token_type_e::LEFT_PAREN, "Expect '(' after 'for'.");
        stmt_t_ptr initializer;
        if (match ({token_type_e::SEMICOLON})) {
            initializer = nullptr;
        } else if (match ({token_type_e::VAR_TOKEN})) {
            initializer = parse_var_declaration();
        } else {
            initializer = parse_expression_statement();
        }

        expr_t_ptr condition = nullptr;
        if (!check (token_type_e::SEMICOLON)) {
            condition = parse_expression();
        }
        consume (token_type_e::SEMICOLON, "Expect ';' after loop condition.");

        expr_t_ptr increment = nullptr;
        if (!check (token_type_e::RIGHT_PAREN)) {
            increment = parse_expression();
        }
        consume (token_type_e::RIGHT_PAREN, "Expect ')' after for clauses.");

        stmt_t_ptr body = parse_statement();

        if (increment != nullptr) {
            stmt_t_ptr increment_expr_stmt = std::make_shared<expr_stmt_t>(increment);
            statement_list_t bodylist;
            bodylist.emplace_back (body);
            bodylist.emplace_back (increment_expr_stmt);
            body = std::make_shared<block_stmt_t> (bodylist);
        }

        if (condition == nullptr) condition = std::make_shared<literal_t>("true", expr_t_e::IS_BOOL);
        body = std::make_shared<while_stmt_t>(condition, body);

        if (initializer != nullptr) {
            statement_list_t bodylist;
            bodylist.emplace_back (initializer);
            bodylist.emplace_back (body);
            body = std::make_shared<block_stmt_t> (bodylist);
        }

        return body;
    }

    stmt_t_ptr parser_t::parse_if_statement() {
        consume (token_type_e::LEFT_PAREN, "Expect '(' after 'if'.");
        expr_t_ptr condition = parse_expression();
        consume (token_type_e::RIGHT_PAREN, "Expect ')' after if condition.");
        stmt_t_ptr thenBranch = parse_statement();
        stmt_t_ptr elseBranch = nullptr;
        if (match ({token_type_e::ELSE_TOKEN})) {
            elseBranch = parse_statement();
        }

        return std::make_shared<if_stmt_t>(condition, thenBranch, elseBranch);
    }

    stmt_t_ptr parser_t::parse_while_statement (void) {
        consume (token_type_e::LEFT_PAREN, "Expect '(' after 'while'.");
        expr_t_ptr condition = parse_expression();
        consume (token_type_e::RIGHT_PAREN, "Expect ')' after condition.");
        stmt_t_ptr body = parse_statement();
    
        return std::make_shared<while_stmt_t>(condition, body);
    }

    stmt_t_ptr parser_t::parse_return_statement() {
        token_t keyword = previous();
        expr_t_ptr value = nullptr; //std::make_shared<literal_t>("nil", expr_t_e::IS_NIL);
        if (!check (token_type_e::SEMICOLON)) {
            value = parse_expression();
        }
        consume (token_type_e::SEMICOLON, "Expect ';' after return value.");
        return std::make_shared<return_stmt_t>(keyword, value);
    }

    expr_t_ptr parser_t::parse_expression() {
        return parse_assignment();
    }

    expr_t_ptr parser_t::parse_assignment() {
        expr_t_ptr expr = parse_or();

        if (match ({token_type_e::EQUAL})) {
            token_t equals = previous();
            expr_t_ptr value = parse_assignment();
            bool expr_is_var_expr = (typeid(*expr) == typeid(variable_t));
            bool expr_is_get_expr = (typeid(*expr) == typeid(get_t));
            if (expr_is_var_expr) {
                auto evp = dynamic_cast<variable_t*>(&*expr);
                token_t name = evp->m_name;
                return std::make_shared<assign_t>(name, value);
            }
            if (expr_is_get_expr) {
                auto egp = dynamic_cast<get_t*>(&*expr);
                return std::make_shared<set_t>(egp->m_object, egp->m_name, value);
            }
            std::string errmsg = parse_error (equals, "Invalid assignment target.");
            std::cerr << errmsg << std::endl;
            throw ParseError();
        }
    
        return expr;
    }

    expr_t_ptr parser_t::parse_equality() {
        expr_t_ptr expr = parse_comparison();

        while (match ({token_type_e::BANG_EQUAL, token_type_e::EQUAL_EQUAL})) {
          token_t op = previous();
          expr_t_ptr right = parse_comparison();
          expr = std::make_shared<binary_t> (expr, op, right, expr_t_e::IS_BOOL);
        }
    
        return expr;
    }

    expr_t_ptr parser_t::parse_comparison() {
        expr_t_ptr expr = parse_term();

        while (match({token_type_e::GREATER, token_type_e::GREATER_EQUAL, token_type_e::LESS, token_type_e::LESS_EQUAL})) {
            token_t op = previous();
            expr_t_ptr right = parse_term();
            expr = std::make_shared<binary_t> (expr, op, right, expr_t_e::IS_BOOL);
        }
    
        return expr;
    }

    expr_t_ptr parser_t::parse_term() {
        expr_t_ptr expr = parse_factor();

        while (match({token_type_e::MINUS, token_type_e::PLUS})) {
            token_t op = previous();
            expr_t_ptr right = parse_factor();
            expr = std::make_shared<binary_t> (expr, op, right, expr->m_expr_type);
        }
    
        return expr;
    }

    expr_t_ptr parser_t::parse_factor() {
        expr_t_ptr expr = parse_unary();

        while (match({token_type_e::SLASH, token_type_e::STAR})) {
            token_t op = previous();
            expr_t_ptr right = parse_unary();
            expr = std::make_shared<binary_t> (expr, op, right, expr->m_expr_type);
        }

        return expr;
    }

    expr_t_ptr parser_t::parse_unary()
    {
        if (match({token_type_e::BANG, token_type_e::MINUS}))
        {
            token_t op = previous();
            expr_t_ptr right = parse_unary();
            return std::make_shared<unary_t>(op, right);
        }

        return parse_call();
    }

    expr_t_ptr parser_t::parse_call()
    {
        expr_t_ptr expr = parse_primary();
        while (true) {
            if (match ({token_type_e::LEFT_PAREN})) {
                expr = finish_call(expr);
            }
            else if (match ({token_type_e::DOT})) {
                token_t name = consume (token_type_e::IDENTIFIER, "Expect property name after '.'.");
                expr = std::make_shared<get_t>(expr, name);
            }
            else {
                break;
            }
        }

        return expr;
    }

    expr_t_ptr parser_t::parse_primary() {
        if (match({token_type_e::FALSE_TOKEN})) return std::make_shared<literal_t> ("false", expr_t_e::IS_BOOL);
        if (match({token_type_e::TRUE_TOKEN})) return std::make_shared<literal_t> ("true", expr_t_e::IS_BOOL);
        if (match({token_type_e::NIL_TOKEN})) return std::make_shared<literal_t> ("nil", expr_t_e::IS_NIL);
        if (match({token_type_e::STRING_TOKEN})) { return std::make_shared<literal_t> (previous().m_literal, expr_t_e::IS_STRING); }
        if (match({token_type_e::NUMBER})) {
            std::string double_as_string = previous().m_literal;
            // std::cout << "parsing number1 [" << double_as_string << "]" << std::endl;
            // double_as_string.erase ( double_as_string.find_last_not_of('0') + 1, std::string::npos );
            // std::cout << "parsing number2 [" << double_as_string << "]" << std::endl;
            // if (double_as_string.back() == '.') {
            //     double_as_string.erase ( double_as_string.find_last_not_of('.') + 1, std::string::npos );
            // }
            // std::cout << "parsing number3 [" << double_as_string << "]" << std::endl;

            return std::make_shared<literal_t> (double_as_string, expr_t_e::IS_NUM);
        }
        if (match ({token_type_e::SUPER_TOKEN})) {
            token_t keyword = previous();
            consume (token_type_e::DOT, "Expect '.' after 'super'.");
            auto method = consume (token_type_e::IDENTIFIER, "Expect superclass method name.");
            // std::cout << "Creating super token with keyword " << keyword.m_lexeme << " and call " << method.m_lexeme << std::endl;
            return std::make_shared<super_t>(keyword, method);
        }
        if (match ({token_type_e::THIS_TOKEN})) return std::make_shared<this_t>(previous());
        if (match ({token_type_e::IDENTIFIER})) return std::make_shared<variable_t>(previous());
        if (match({token_type_e::LEFT_PAREN})) {
            expr_t_ptr expr = parse_expression();
            consume(token_type_e::RIGHT_PAREN, "Expect ')' after expression.");
            return std::make_shared<grouping_t> (expr);
        }
        m_last_error = error_code_t::COMPILE_ERROR;
        throw RuntimeError (peek(), "Expect expression.");
    }

    expr_t_ptr parser_t::parse_or() {
        expr_t_ptr expr = parse_and();

        while (match ({token_type_e::OR_TOKEN})) {
          token_t op = previous();
          expr_t_ptr right = parse_and();
          expr = std::make_shared<logical_t>(expr, op, right);
        }
    
        return expr;
    }

    expr_t_ptr parser_t::parse_and() {
        expr_t_ptr expr = parse_equality();

        while (match ({token_type_e::AND_TOKEN})) {
          token_t op = previous();
          expr_t_ptr right = parse_equality();
          expr = std::make_shared<logical_t>(expr, op, right);
        }
    
        return expr;
    }

    expr_t_ptr parser_t::finish_call (expr_t_ptr callee) {
        std::vector<expr_t_ptr> arguments;
        if (!check (token_type_e::RIGHT_PAREN)) {
            do {
                if (arguments.size() >= 255) {
                    auto errmsg = parse_error(peek(), "Can't have more than 255 arguments.");
                    std::cerr << errmsg << std::endl;
                    throw ParseError();
                }
                arguments.emplace_back (parse_expression());
            }
            while (match ({token_type_e::COMMA}));
        }
        token_t paren = consume (token_type_e::RIGHT_PAREN, "Expect ')' after arguments.");
        return std::make_shared<call_t>(callee, paren, arguments);
    }

} // namespace clox
