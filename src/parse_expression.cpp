#include "parser/parser.hpp"

#include <iostream>

void Parser::advance(){
    if (current_idx < token.size()-1){
        current_idx++;
    }
}

std::unique_ptr<Expr> Parser::expression(){
    return assignment();
}

void Parser::print_syntax_error(std::string lexeme, int line){
    std::cerr << "[line " << line << "] Error at '" << lexeme << "': Expect expression." << std::endl;
    syntax_error = true;
}

std::unique_ptr<Expr> Parser::equality(){
    auto node = comparison();
    if (token[current_idx].type == BANG_EQUAL || token[current_idx].type == EQUAL_EQUAL){
        TokenType type = token[current_idx].type;
        int line = token[current_idx].line;
        advance();
        auto right = comparison();
        if (right == nullptr){
            syntax_error = true;
            return nullptr;
        }
        node = std::make_unique<BinaryNode>(type, std::move(node), std::move(right), line);
    }
    return node;
}
std::unique_ptr<Expr> Parser::comparison(){
    auto node = term();
    while (token[current_idx].type == GREATER || token[current_idx].type == GREATER_EQUAL ||
        token[current_idx].type == LESS || token[current_idx].type == LESS_EQUAL){

        TokenType op_type = token[current_idx].type;
        int line = token[current_idx].line;
        advance();
        auto right = term();
        if (right == nullptr){
            print_syntax_error(token[current_idx].lexeme, token[current_idx].line);
            return nullptr;
        }
        node = std::make_unique<BinaryNode>(op_type, std::move(node), std::move(right), line);
    }
    return node;
}
std::unique_ptr<Expr> Parser::term(){
    auto node = factor();
    while (token[current_idx].type == PLUS || token[current_idx].type == MINUS){
        TokenType op_type = token[current_idx].type;
        int line = token[current_idx].line;
        advance();
        auto right = factor();
        if (right == nullptr){
            print_syntax_error(token[current_idx].lexeme, token[current_idx].line);
            return nullptr;
        }
        node = std::make_unique<BinaryNode>(op_type, std::move(node), std::move(right), line);
    }
    return node;
}
std::unique_ptr<Expr> Parser::factor(){
    auto node = unary();
    while (token[current_idx].type == STAR || token[current_idx].type == SLASH){
        TokenType op_type = token[current_idx].type;
        int line = token[current_idx].line;
        advance();
        auto right = unary();
        if (right == nullptr){
            print_syntax_error(token[current_idx].lexeme, token[current_idx].line);
            return nullptr;
        }
        node = std::make_unique<BinaryNode>(op_type, std::move(node), std::move(right), line);
    }
    return node;
}
std::unique_ptr<Expr> Parser::unary(){
    if (token[current_idx].type == BANG || token[current_idx].type == MINUS){
        TokenType op_type = token[current_idx].type;
        int line = token[current_idx].line;
        advance();
        auto right = unary();
        if (right == nullptr){
            print_syntax_error(token[current_idx].lexeme, token[current_idx].line);
            return nullptr;
        }
        return std::make_unique<UnaryNode>(op_type, std::move(right), line);
    }
    return call();
}

std::unique_ptr<Expr> Parser::primary(){
    if (token[current_idx].type == NUMBER || token[current_idx].type == STRING ||
        token[current_idx].type == TRUE || token[current_idx].type == FALSE || 
        token[current_idx].type == NIL) {

        TokenType type = token[current_idx].type;
        std::string lexeme = token[current_idx].lexeme;
        int line = token[current_idx].line;
        advance();

        return std::make_unique<LiteralNode>(type, lexeme, line);
    } else if (token[current_idx].type == LEFT_PAREN) {
        advance();
        auto expr = expression();
        if (expr == nullptr) {
            syntax_error = true;
            return nullptr;
        }

        if (token[current_idx].type == RIGHT_PAREN){
            int line = token[current_idx].line;
            advance();
            return std::make_unique<GroupNode>(std::move(expr), line);
        } else {
            syntax_error = true;
        }
    } else if (token[current_idx].type == IDENTIFIER){
        std::string lexeme = token[current_idx].lexeme;
        int line = token[current_idx].line;
        advance();
        return std::make_unique<Variable>(lexeme, line);
    } else if (token[current_idx].type == THIS){
        std::string lexeme = token[current_idx].lexeme;
        int line = token[current_idx].line;
        advance();
        return std::make_unique<ThisExpr>(lexeme, line);
    } else if (token[current_idx].type == SUPER){
        std::string lexeme = token[current_idx].lexeme;
        int line = token[current_idx].line;
        advance();

        if (token[current_idx].type == DOT){
            advance();
            if (token[current_idx].type == IDENTIFIER){
                std::string method = token[current_idx].lexeme;
                advance();
                return std::make_unique<SuperExpr>(lexeme, method, line);
            }
        } else {
            std::cerr << "[line " << line << "] Error at '" << token[current_idx].lexeme << "': Expect '.' after 'super'." << std::endl;
            syntax_error = true;
            advance();
            return nullptr;
        }

    }
    return nullptr;
}

std::unique_ptr<Expr> Parser::logic_or(){
    auto node = logic_and();
    while (token[current_idx].type == OR){
        advance();
        auto right = logic_and();
        node = std::make_unique<Logical>(std::move(node), std::move(right), OR);
    }
    return node;
}

std::unique_ptr<Expr> Parser::logic_and(){
    auto node = equality();
    while (token[current_idx].type == AND){
        advance();
        auto right = equality();
        node = std::make_unique<Logical>(std::move(node), std::move(right), AND);
    }
    return node;
}

std::unique_ptr<Expr> Parser::call(){
    auto node = primary();
    int line = token[current_idx].line;
    while (true){
        if (token[current_idx].type == LEFT_PAREN){
            advance();
            node = arguments(std::move(node));
        } else if (token[current_idx].type == DOT){
            advance();
            if (token[current_idx].type == IDENTIFIER){
                std::string name = token[current_idx].lexeme;
                advance();
                node = std::make_unique<GetExpr>(std::move(node), name, line);
            }
        } else {
            break;
        }
    }
    return node;
}

std::unique_ptr<Expr> Parser::arguments(std::unique_ptr<Expr> callee){
    std::vector<std::unique_ptr<Expr>> args;
    if (token[current_idx].type != RIGHT_PAREN){
        args.push_back(expression()); // First expression
        
        while (token[current_idx].type == COMMA) {
            advance();
            args.push_back(expression());
        }
    }
    int line = token[current_idx].line;
    advance(); // Skip right bracket
    return std::make_unique<FunctionCall>(std::move(callee), std::move(args), line);
}