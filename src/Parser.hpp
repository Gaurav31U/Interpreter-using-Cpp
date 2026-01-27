#pragma once

#include <exception>
#include <memory>
#include <vector>

#include "Expression.hpp"
#include "Statement.hpp"
#include "Tokens.hpp"

namespace syntax {

class ParseError : public std::exception {};

class Parser {
public:
    Parser(const std::vector<Token>& tokens) : _tokens(tokens) {};

    std::shared_ptr<Expression> parseExpression();
    std::vector<std::shared_ptr<Statement>> parse();

private:
    std::vector<Token> _tokens;
    size_t _current = 0;

    // Core Parsers
    std::shared_ptr<Expression> expression();
    std::shared_ptr<Expression> assignment();
    std::shared_ptr<Expression> logic_or();
    std::shared_ptr<Expression> logic_and();
    std::shared_ptr<Expression> equality();
    std::shared_ptr<Expression> comparison();
    std::shared_ptr<Expression> term();
    std::shared_ptr<Expression> factor();
    std::shared_ptr<Expression> unary();
    std::shared_ptr<Expression> finishCall(const std::shared_ptr<Expression>& callee);
    std::shared_ptr<Expression> call();
    std::shared_ptr<Expression> primary();
    std::shared_ptr<Statement> declaration();
    std::shared_ptr<Statement> varDeclaration();
    std::shared_ptr<Statement> statement();
    std::shared_ptr<Statement> printStatement();
    std::shared_ptr<Statement> exprStatement();
    FunctionStatement functionStatement(const std::string& functionType);
    std::list<std::shared_ptr<Statement>> block();
    std::shared_ptr<Statement> ifStatement();
    std::shared_ptr<Statement> whileStatement();
    std::shared_ptr<Statement> forStatement();
    std::shared_ptr<Statement> returnStatement();
    std::shared_ptr<Statement> classDeclaration();

    // Helpers
    bool isAtEnd();
    bool match(std::vector<TokenType> types);
    bool check(TokenType type);
    Token advance();
    Token peek();
    Token previous();
    Token consume(TokenType type, const std::string& message);
    ParseError error(Token token, const std::string& message);
    void synchronize();
};

} // namespace syntax
