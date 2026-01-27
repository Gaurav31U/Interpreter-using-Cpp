#ifndef PARSER_HPP
#define PARSER_HPP

#include "structs.hpp"
#include "nodes/expr.hpp"
#include "nodes/stmt.hpp"

#include <vector>
#include <vector>
#include <string>
#include <memory>

/* Context-free Grammar
expression     → assignment ;
assignment     → ( call "." )? IDENTIFIER "=" assignment | logic_or ;
logic_or       → logic_and ( "or" logic_and )* ;
logic_and      → equality ( "and" equality )* ;
equality       → comparison ( ( "!=" | "==" ) comparison )* ;
comparison     → term ( ( ">" | ">=" | "<" | "<=" ) term )* ;
term           → factor ( ( "-" | "+" ) factor )* ;
factor         → unary ( ( "/" | "*" ) unary )* ;
unary          → ( "!" | "-" ) unary | call ;
call           → primary ( "(" arguments? ")" | "." IDENTIFIER )* ;
arguments      → expression ( "," expression )* ;
primary        → "true" | "false" | "nil" | "this" | NUMBER | STRING | IDENTIFIER | "(" expression ")" | "super" "." IDENTIFIER ;

program        → declaration* EOF ;
declaration    → classDecl| funDecl | varDecl | statement ;
classDecl      → "class" IDENTIFIER ( "<" IDENTIFIER )? "{" function* "}" ;
funDecl        → "fun" function ;
function       → IDENTIFIER "(" parameters? ")" block ;
parameters     → IDENTIFIER ( "," IDENTIFIER )* ;
varDecl        → "var" IDENTIFIER ( "=" expression )? ";" ;
statement      → exprStmt | forStmt | ifStmt | printStmt | returnStmt | whileStmt | block ;
forStmt        → "for" "(" ( varDecl | exprStmt | ";" ) expression? ";" expression? ")" statement ;
whileStmt      → "while" "(" expression ")" statement ;
exprStmt       → expression ";" ;
printStmt      → "print" expression ";" ;
ifStmt         → "if" "(" expression ")" statement ( "else" statement )? ;
returnStmt     → "return" expression? ";" ;

*/

class Parser {
    private:
        std::vector<Token> token;
        int current_idx;
        bool syntax_error;
    public:
        Parser(std::vector<Token> token)
            : current_idx(0), syntax_error(false) {
            this->token = std::move(token);
        }

        // Expression
        std::unique_ptr<Expr> expression();
        std::unique_ptr<Expr> equality();
        std::unique_ptr<Expr> comparison();
        std::unique_ptr<Expr> term();
        std::unique_ptr<Expr> factor();
        std::unique_ptr<Expr> unary();
        std::unique_ptr<Expr> primary();

        // Statement
        std::vector<std::unique_ptr<Stmt>> program();
        std::unique_ptr<Stmt> statement();
        std::unique_ptr<Stmt> exprStmt();
        std::unique_ptr<Stmt> printStmt();
        std::unique_ptr<Stmt> ifStmt();
        std::unique_ptr<Stmt> whileStmt();
        std::unique_ptr<Stmt> forStmt();

        // Variables
        std::unique_ptr<Stmt> varDecl();
        std::unique_ptr<Stmt> declaration();
        std::unique_ptr<Expr> assignment();
        std::vector<std::unique_ptr<Stmt>> block();

        // Logical operators
        std::unique_ptr<Expr> logic_or();
        std::unique_ptr<Expr> logic_and();

        // Functions calls
        std::unique_ptr<Expr> call();
        std::unique_ptr<Expr> arguments(std::unique_ptr<Expr> callee);

        // Function declaration
        std::unique_ptr<Stmt> funDecl();
        std::unique_ptr<Function> function();
        std::vector<std::string> parameters();
        std::unique_ptr<Stmt> returnStmt();

        // Classes
        std::unique_ptr<Stmt> classDecl();

        void print_syntax_error(std::string lexeme, int line);

        void advance();

        bool get_error() { return syntax_error; }
};

#endif