#include "parser/parser.hpp"
#include "helper.hpp"
// #include "nodes/expr.hpp"

#include <iostream>

std::vector<std::unique_ptr<Stmt>> Parser::program(){
    std::vector<std::unique_ptr<Stmt>> stmnts;
    while (token[current_idx].type != EOF_){
        auto node = declaration();
        if (node != nullptr){
            stmnts.push_back(std::move(node));
        } else {
            syntax_error = true;
            // std::cout << "error\n";
            return {};
        }
    }
    return stmnts;
}

std::unique_ptr<Stmt> Parser::statement(){
    if (token[current_idx].type == PRINT){
        advance();
        return printStmt();
    } else if (token[current_idx].type == LEFT_BRACE){
        advance();
        return std::make_unique<BlockNode>(std::move(block()));
    } else if (token[current_idx].type == IF){
        advance();
        return ifStmt();
    } else if (token[current_idx].type == WHILE){
        advance();
        return whileStmt();
    } else if (token[current_idx].type == FOR){
        advance();
        return forStmt();
    } else if (token[current_idx].type == RETURN){
        advance();
        return returnStmt();
    }
    return exprStmt();
}

std::unique_ptr<Stmt> Parser::exprStmt(){
    auto node = expression();
    if (token[current_idx].type == SEMICOLON){
        advance();
        return std::make_unique<ExpressionStmt>(std::move(node));
    }
    return nullptr;
}

std::unique_ptr<Stmt> Parser::printStmt(){
    auto expr = expression();
    if (expr == nullptr){
        syntax_error = true;
        return nullptr;
    }

    if (token[current_idx].type == SEMICOLON){
        int line = token[current_idx].line;
        advance();
        return std::make_unique<PrintStmt>(std::move(expr), line);
    } else {
        return nullptr;
    }
}
/* Variables */
std::unique_ptr<Stmt> Parser::varDecl(){
    if (token[current_idx].type == IDENTIFIER){
        std::string name = token[current_idx].lexeme;
        advance();
        if (token[current_idx].type == EQUAL){
            advance();
            auto expr = expression();
            if (token[current_idx].type == SEMICOLON){
                int line = token[current_idx].line;
                advance();
                return std::make_unique<VarDecl>(name, std::move(expr), line);
            }
        } else if (token[current_idx].type == SEMICOLON){ // Uninitialized variable
            int line = token[current_idx].line;
            advance();
            return std::make_unique<VarDecl>(name, nullptr, line);
        }
    }
    return nullptr;
}

std::unique_ptr<Stmt> Parser::declaration(){
    if (token[current_idx].type == VAR){
        advance();
        return varDecl();
    } else if (token[current_idx].type == FUN){
        advance();
        return funDecl();
    } else if (token[current_idx].type == CLASS){
        advance();
        return classDecl();
    }
    return statement();
}

std::unique_ptr<Expr> Parser::assignment(){
    auto node = logic_or();
    if (token[current_idx].type == EQUAL){
        advance();
        auto expr = assignment();
        // Check if expr is a Variable type
        if (node->expr_type() == ExprType::VARIABLE){
            auto* varExpr = static_cast<Variable*>(node.get());
            return std::make_unique<AssignVar>(std::move(expr), varExpr->name);
        } else if (node->expr_type() == ExprType::GET){
            auto* getExpr = static_cast<GetExpr*>(node.get());
            return std::make_unique<SetExpr>(std::move(getExpr->object), std::move(expr), getExpr->name);
        }
    }
    return node;
}

std::vector<std::unique_ptr<Stmt>> Parser::block(){
    std::vector<std::unique_ptr<Stmt>> statements;
    while (token[current_idx].type != RIGHT_BRACE && current_idx < token.size()-1){
        auto decl = declaration();
        statements.emplace_back(std::move(decl));
    }

    if (current_idx >= token.size()-1){
        std::cerr << "[line " << token[current_idx-1].line << "] Error at end: Expect '}'." << std::endl;
        syntax_error = true;
        return {};
    }
    advance();
    return statements;
}

std::unique_ptr<Stmt> Parser::ifStmt(){
    if (token[current_idx].type == LEFT_PAREN){
        advance();
        auto condition = expression();
        
        if (token[current_idx].type == RIGHT_PAREN){
            advance();
            auto stmnt = statement();
            std::unique_ptr<Stmt> else_stmnt;
            if (token[current_idx].type == ELSE){
                advance();
                std::string lexeme = token[current_idx].lexeme;
                int line = token[current_idx].line;
                else_stmnt = statement();
                if (else_stmnt == nullptr){
                    print_syntax_error(lexeme, line);
                    return nullptr;
                }
            }
            return std::make_unique<IfNode>(std::move(condition), std::move(stmnt), std::move(else_stmnt));
        }
    }
    return nullptr;
}

std::unique_ptr<Stmt> Parser::whileStmt(){
    if (token[current_idx].type == LEFT_PAREN){
        advance();
        auto expr = expression();
        std::unique_ptr<Stmt> stmnt;
        if (token[current_idx].type == RIGHT_PAREN){
            advance();
            stmnt = statement();
        }
        // Right node is the statement to infinitely run
        return std::make_unique<WhileStmt>(std::move(expr), std::move(stmnt));
    }
    return nullptr;
}

std::unique_ptr<Stmt> Parser::forStmt(){
    if (token[current_idx].type == LEFT_PAREN){
        advance();
        std::unique_ptr<Stmt> initializer;

        if (token[current_idx].type == VAR){
            advance();
            std::string lexeme = token[current_idx].lexeme;
            int line = token[current_idx].line;
            initializer = varDecl();
            if (initializer == nullptr){
                print_syntax_error(lexeme, line);
                return nullptr;
            }
        } else if (token[current_idx].type == SEMICOLON){
            advance();
            initializer = nullptr;
        } else {
            std::string lexeme = token[current_idx].lexeme;
            int line = token[current_idx].line;
            
            initializer = exprStmt();
            if (initializer == nullptr){
                print_syntax_error(lexeme, line);
                return nullptr;
            }
        }

        std::string cond_lexeme = token[current_idx].lexeme;
        int cond_line = token[current_idx].line;

        auto condition = expression();
        if (condition == nullptr){
            print_syntax_error(cond_lexeme, cond_line);
            return nullptr;
        }

        if (token[current_idx].type == SEMICOLON){
            advance();
            auto increment = expression();
            if (token[current_idx].type == RIGHT_PAREN){
                advance();
                std::string stmnt_lexeme = token[current_idx].lexeme;
                int stmnt_line = token[current_idx].line;

                auto stmnt = statement();
                if (stmnt == nullptr){
                    print_syntax_error(stmnt_lexeme, stmnt_line);
                    return nullptr;
                }
                return std::make_unique<ForStmt>(std::move(initializer), std::move(condition), std::move(increment), std::move(stmnt));
            }
        }
    }
    return nullptr;
}

std::unique_ptr<Stmt> Parser::funDecl(){
    return function();
}

std::unique_ptr<Function> Parser::function(){
    if (token[current_idx].type == IDENTIFIER){
        std::string func_name = token[current_idx].lexeme;
        advance();
        std::vector<std::string> args;
        if (token[current_idx].type == LEFT_PAREN){
            advance();

            // If there's arguments
            if (token[current_idx].type == RIGHT_PAREN){
                advance();
            } else { // There are no arguments
                args = parameters();
                if (token[current_idx].type != RIGHT_PAREN){
                    std::cerr << "Expected ')' after parameters" << std::endl;
                    syntax_error = 1;
                    return nullptr;
                }
                advance(); // Skip right bracket
            }

            if (token[current_idx].type == LEFT_BRACE){
                advance();
            }

            auto body = block();
            return std::make_unique<Function>(func_name, args, std::move(body));
        }
    }
    
    return nullptr;
}

std::vector<std::string> Parser::parameters(){
    std::vector<std::string> params;
    if (token[current_idx].type == IDENTIFIER){
        params.push_back(token[current_idx].lexeme);
        advance();
        while (token[current_idx].type == COMMA) {
            advance();
            params.push_back(token[current_idx].lexeme);
            if (token[current_idx].type == IDENTIFIER) {
                if (params.size() >= 255){
                    std::cerr << "Can't have more than 255 parameters." << std::endl;
                    syntax_error = 1;
                }
                advance();
            }
        }
    } else {
        return {};
    }
    return params;
}

std::unique_ptr<Stmt> Parser::returnStmt(){
    std::unique_ptr<Expr> value;
    int line = token[current_idx].line;
    if (token[current_idx].type != SEMICOLON){
        value = expression();
    }
    if (token[current_idx].type == SEMICOLON){
        advance();
    } else {
        std::cerr << "Expected ';' after return statement" << std::endl;
        std::cerr << "[line " << token[current_idx].line << "]" << std::endl;
        syntax_error = true;
        return nullptr;
    }
    return std::make_unique<FunctionReturn>(std::move(value), line);
}

std::unique_ptr<Stmt> Parser::classDecl(){
    if (token[current_idx].type == IDENTIFIER){
        std::string name = token[current_idx].lexeme;
        advance();

        std::unique_ptr<Variable> superclass = nullptr;
        if (token[current_idx].type == LESS){
            advance();

            if (token[current_idx].type == IDENTIFIER){
                std::string superclass_name = token[current_idx].lexeme;
                int line = token[current_idx].line;
                advance();
                superclass = std::make_unique<Variable>(superclass_name, line);
            }
        }

        if (token[current_idx].type == LEFT_BRACE){
            advance();
            std::vector<std::unique_ptr<Function>> statements;
            while (token[current_idx].type != RIGHT_BRACE){
                auto node = function();
                if (node != nullptr){
                    statements.emplace_back(std::move(node));
                }
            }

            if (token[current_idx].type == RIGHT_BRACE){
                advance();
                return std::make_unique<ClassStmt>(std::move(statements), std::move(superclass), name);
            }
        }
    }
    return nullptr;
}