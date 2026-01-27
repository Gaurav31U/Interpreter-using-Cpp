#pragma once

#include <string>
#include <vector>

#include "token.h"
#include "expressions/expr.h"
#include "expressions/stmt.h"
#include "expressions/function_stmt.h"

namespace clox {

using tokenlist_t = std::vector<token_t>;

class parser_t
{
public:
    parser_t (tokenlist_t tokens);
    statement_list_t parse (void);
    expr_t_ptr parse_expression (void);
    error_code_t getLastError (void);

private:
    bool match (token_type_list_t types);
    token_t consume (token_type_e type, const std::string& message);
    void synchronize (void);
    bool isAtEnd (void);
    token_t advance (void);
    token_t peek (void);
    token_t previous (void);
    bool check (token_type_e type);
    stmt_t_ptr parse_statement (void);
    stmt_t_ptr parse_print_statement (void);
    stmt_t_ptr parse_expression_statement (void);
    stmt_t_ptr parse_declaration (void);
    stmt_t_ptr parse_var_declaration (void);
    stmt_t_ptr parse_class_declaration (void);
    std::vector<stmt_t_ptr> parse_block_statement (void);
    function_stmt_ptr parse_function (std::string kind);
    stmt_t_ptr parse_for_statement (void);
    stmt_t_ptr parse_if_statement (void);
    stmt_t_ptr parse_while_statement (void);
    stmt_t_ptr parse_return_statement (void);
    expr_t_ptr parse_assignment (void);
    expr_t_ptr parse_equality (void);
    expr_t_ptr parse_comparison (void);
    expr_t_ptr parse_term (void);
    expr_t_ptr parse_factor (void);
    expr_t_ptr parse_unary (void);
    expr_t_ptr parse_call (void);
    expr_t_ptr parse_primary (void);
    expr_t_ptr parse_or (void);
    expr_t_ptr parse_and (void);
    expr_t_ptr finish_call (expr_t_ptr callee);

private:
    tokenlist_t m_tokens;
    std::size_t m_current = 0;
    error_code_t m_last_error = error_code_t::OK;
};

} // namespace clox
