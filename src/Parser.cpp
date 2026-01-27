#include "Parser.hpp"
#include "Errors.hpp"

namespace syntax {

std::shared_ptr<Expression> Parser::expression() {
    return assignment();
}

std::shared_ptr<Expression> Parser::assignment() {
    std::shared_ptr<Expression> expr = logic_or();
    if (match({TokenType::EQUAL})) {
        Token eq = previous();
        std::shared_ptr<Expression> value = assignment();
        if (expr != nullptr && std::holds_alternative<VariableExpression>(*expr)) {
            VariableExpression v = std::get<VariableExpression>(*expr);
            Token name = v.name;
            return std::make_shared<Expression>(AssignExpression{name, value});
        } else if (expr != nullptr && std::holds_alternative<GetExpression>(*expr)) {
            GetExpression g = std::get<GetExpression>(*expr);
            return std::make_shared<Expression>(SetExpression{g.object, g.name, value});
        }
        errors::error(eq, "Invalid assignment target.");
    }
    return expr;
}

std::shared_ptr<Expression> Parser::logic_or() {
    auto expr = logic_and();
    while (match({TokenType::OR})) {
        Token op = previous();
        auto rightExpr = logic_and();
        expr = std::make_shared<Expression>(LogicalExpression{expr, op, rightExpr});
    }
    return expr;
}

std::shared_ptr<Expression> Parser::logic_and() {
    auto expr = equality();
    while (match({TokenType::AND})) {
        Token op = previous();
        auto rightExpr = equality();
        expr = std::make_shared<Expression>(LogicalExpression{expr, op, rightExpr});
    }
    return expr;
}

std::shared_ptr<Expression> Parser::equality() {
    std::shared_ptr<Expression> expr1 = comparison();
    while (match({TokenType::BANG_EQUAL, TokenType::EQUAL_EQUAL})) {
        Token op = previous();
        std::shared_ptr<Expression> expr2 = comparison();
        expr1 = std::make_shared<Expression>(BinaryExpression{expr1, op, expr2});
    }
    return expr1;
}

std::shared_ptr<Expression> Parser::comparison() {
    std::shared_ptr<Expression> expr1 = term();
    while (match({TokenType::GREATER, TokenType::GREATER_EQUAL, TokenType::LESS, TokenType::LESS_EQUAL})) {
        Token op = previous();
        std::shared_ptr<Expression> expr2 = term();
        expr1 = std::make_shared<Expression>(BinaryExpression{expr1, op, expr2});
    }
    return expr1;
}

std::shared_ptr<Expression> Parser::term() {
    std::shared_ptr<Expression> expr1 = factor();
    while (match({TokenType::PLUS, TokenType::MINUS})) {
        Token op = previous();
        std::shared_ptr<Expression> expr2 = factor();
        expr1 = std::make_shared<Expression>(BinaryExpression{expr1, op, expr2});
    }
    return expr1;
}

std::shared_ptr<Expression> Parser::factor() {
    std::shared_ptr<Expression> expr1 = unary();
    while (match({TokenType::STAR, TokenType::SLASH})) {
        Token op = previous();
        std::shared_ptr<Expression> expr2 = unary();
        expr1 = std::make_shared<Expression>(BinaryExpression{expr1, op, expr2});
    }
    return expr1;
}

std::shared_ptr<Expression> Parser::unary() {
    if (match({TokenType::MINUS, TokenType::BANG})) {
        Token op = previous();
        std::shared_ptr<Expression> expr = unary();
        return std::make_shared<Expression>(UnaryExpression{op, expr});
    }
    return call();
}

std::shared_ptr<Expression> Parser::finishCall(const std::shared_ptr<Expression>& callee) {
    std::list<std::shared_ptr<Expression>> arguments;
    if (!check(TokenType::RIGHT_PAREN)) {
        do {
            if (arguments.size() >= 255) {
                errors::error(peek(), "Can't have more than 255 arguments.");
            }
            arguments.push_back(expression());
        } while (match({TokenType::COMMA}));
    }
    Token paren = consume(TokenType::RIGHT_PAREN, "Expect ')' after arguments.");
    return std::make_shared<Expression>(CallExpression{callee, paren, arguments});
}

std::shared_ptr<Expression> Parser::call() {
    auto expr = primary();
    while (true) {
        if (match({TokenType::LEFT_PAREN})) {
            expr = finishCall(expr);
        } else if (match({TokenType::DOT})) {
            Token name = consume(TokenType::IDENTIFIER, "Expect property name after '.'.");
            expr = std::make_shared<Expression>(GetExpression{expr, name});
        } else {
            break;
        }
    }

    return expr;
}

std::shared_ptr<Expression> Parser::primary() {
    if (match({TokenType::FALSE})) {
        return std::make_shared<Expression>(LiteralExpression{"false", false});
    }
    if (match({TokenType::TRUE})) {
        return std::make_shared<Expression>(LiteralExpression{"true", true});
    }
    if (match({TokenType::NUMBER, TokenType::STRING, TokenType::NIL})) {
        return std::make_shared<Expression>(LiteralExpression{previous().lexeme, previous().literal});
    }
    if (match({TokenType::IDENTIFIER})) {
        return std::make_shared<Expression>(VariableExpression{previous()});
    }
    if (match({TokenType::LEFT_PAREN})) {
        std::shared_ptr<Expression> innerExpr = expression();
        consume(TokenType::RIGHT_PAREN, "Expect ')' after expression");
        return std::make_shared<Expression>(GroupingExpression{innerExpr});
    }
    if (match({TokenType::SUPER})) {
        Token keyword = previous();
        consume(TokenType::DOT, "Expect '.' after 'super'.");
        Token method = consume(TokenType::IDENTIFIER, "Expect superclass method name.");
        return std::make_shared<Expression>(SuperExpression{keyword, method});
    }
    if (match({TokenType::THIS})) {
        return std::make_shared<Expression>(ThisExpression{previous()});
    }
    throw error(peek(), "Expect expression.");
}

std::shared_ptr<Statement> Parser::declaration() {
    try {
        if (match({TokenType::VAR})) {
            return varDeclaration();
        }
        if (match({TokenType::CLASS})) {
            return classDeclaration();
        }
        if (match({TokenType::FUN})) {
            return std::make_shared<Statement>(functionStatement("function"));
        }
        return statement();
    } catch (ParseError error) {
        synchronize();
        return nullptr;
    }
}

std::shared_ptr<Statement> Parser::statement() {
    if (match({TokenType::FOR})) {
        return forStatement();
    }
    if (match({TokenType::IF})) {
        return ifStatement();
    }
    if (match({TokenType::PRINT})) {
        return printStatement();
    }
    if (match({TokenType::RETURN})) {
        return returnStatement();
    }
    if (match({TokenType::WHILE})) {
        return whileStatement();
    }
    if (match({TokenType::LEFT_BRACE})) {
        return std::make_shared<Statement>(BlockStatement{block()});
    }
    return exprStatement();
}

std::shared_ptr<Statement> Parser::varDeclaration() {
    Token name = consume(TokenType::IDENTIFIER, "Expect variant name.");

    std::shared_ptr<Expression> initializer = nullptr;
    if (match({TokenType::EQUAL})) {
        initializer = expression();
    }
    consume(TokenType::SEMICOLON, "Expect ';' after variable declaration.");
    return std::make_shared<Statement>(VarStatement{name, initializer});
}

FunctionStatement Parser::functionStatement(const std::string& functionType) {
    Token name = consume(TokenType::IDENTIFIER, "Expect " + functionType + " name.");
    consume(TokenType::LEFT_PAREN, "Expect '(' after " + functionType + " name.");
    std::list<Token> parameters;
    if (!check(TokenType::RIGHT_PAREN)) {
        do {
            if (parameters.size() >= 255) {
                errors:error(peek(), "Can't have more than 255 parameters.");
            }
            parameters.push_back(consume(TokenType::IDENTIFIER, "Expect parameter name."));
        } while (match({TokenType::COMMA}));
    }
    consume(TokenType::RIGHT_PAREN, "Expect ')' after parameters.");

    consume(TokenType::LEFT_BRACE, "Expect '{' before " + functionType + " body.");
    auto body = block();
    return FunctionStatement{name, parameters, body};
}

std::shared_ptr<Statement> Parser::classDeclaration() {
    Token name = consume(TokenType::IDENTIFIER, "Expect class name.");

    std::shared_ptr<VariableExpression> superclass = nullptr;
    if (match({TokenType::LESS})) {
        consume(TokenType::IDENTIFIER, "Expect superclass name.");
        superclass = std::make_shared<VariableExpression>(VariableExpression{previous()});
    }
    consume(TokenType::LEFT_BRACE, "Expect '{' before class body.");

    std::list<FunctionStatement> methods;
    while(!check(TokenType::RIGHT_BRACE) && !isAtEnd()) {
        methods.push_back(functionStatement("method"));
    }

    consume(TokenType::RIGHT_BRACE, "Expect '}' after class body.");
    return std::make_shared<Statement>(ClassStatement{name, superclass, methods});
}

std::shared_ptr<Statement> Parser::printStatement() {
    auto expr = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after value.");
    return std::make_shared<Statement>(PrintStatement{expr});
}

std::shared_ptr<Statement> Parser::returnStatement() {
    Token keyword = previous();
    std::shared_ptr<Expression> expr = nullptr;
    if (!check(TokenType::SEMICOLON)) {
        expr = expression();
    }
    consume(TokenType::SEMICOLON, "Expect ';' after return value.");
    return std::make_shared<Statement>(ReturnStatement{keyword, expr});
}

std::shared_ptr<Statement> Parser::exprStatement() {
    auto expr = expression();
    consume(TokenType::SEMICOLON, "Expect ';' after expression.");
    return std::make_shared<Statement>(ExprStatement{expr});
}

std::list<std::shared_ptr<Statement>> Parser::block() {
    std::list<std::shared_ptr<Statement>> statements;
    while (!check(TokenType::RIGHT_BRACE) && !isAtEnd()) {
        statements.push_back(declaration());
    }

    consume(TokenType::RIGHT_BRACE, "Expect '}' after block.");
    return statements;
}

std::shared_ptr<Statement> Parser::ifStatement() {
    consume(TokenType::LEFT_PAREN, "Expect '(' after 'if'.");
    auto condition = expression();
    consume(TokenType::RIGHT_PAREN, "Expect ')' after if condition.");

    auto thenBranch = statement();
    std::shared_ptr<Statement> elseBranch = nullptr;
    if (match({TokenType::ELSE})) {
        elseBranch = statement();
    }
    return std::make_shared<Statement>(IfStatement{condition, thenBranch, elseBranch});
}

std::shared_ptr<Statement> Parser::whileStatement() {
    consume(TokenType::LEFT_PAREN, "Expect '(' after 'while'.");
    auto condition = expression();
    consume(TokenType::RIGHT_PAREN, "Expect ')' after condition.");
    auto body = statement();
    return std::make_shared<Statement>(WhileStatement{condition, body});
}

std::shared_ptr<Statement> Parser::forStatement() {
    consume(TokenType::LEFT_PAREN, "Expect '(' after 'for'.");

    std::shared_ptr<Statement> initializer;
    if (match({TokenType::SEMICOLON})) {
        initializer = nullptr;
    } else if (match({TokenType::VAR})) {
        initializer = varDeclaration();
    } else {
        initializer = exprStatement();
    }

    std::shared_ptr<Expression> condition = nullptr;
    if (!check(TokenType::SEMICOLON)) {
        condition = expression();
    }
    consume(TokenType::SEMICOLON, "Expect ';' after loop condition.");

    
    std::shared_ptr<Expression> increment = nullptr;
    if (!check(TokenType::RIGHT_PAREN)) {
        increment = expression();
    }
    consume(TokenType::RIGHT_PAREN, "Expect ')' after for clauses.");

    auto body = statement();

    if (increment != nullptr) {
        auto incrStatement = std::make_shared<Statement>(ExprStatement{increment});
        body = std::make_shared<Statement>(BlockStatement{{body, incrStatement}});
    }

    if (condition == nullptr) {
        condition = std::make_shared<Expression>(LiteralExpression{"true", true});
    }
    body = std::make_shared<Statement>(WhileStatement{condition, body});

    if (initializer != nullptr) {
        body = std::make_shared<Statement>(BlockStatement{{initializer, body}});
    }

    return body;
}

bool Parser::match(std::vector<TokenType> types) {
    for (const auto& type : types) {
        if (check(type)) {
            advance();
            return true;
        }
    }
    return false;
}

bool Parser::check(TokenType type) {
    if (isAtEnd()) {
        return false;
    }
    return peek().type == type;
}

bool Parser::isAtEnd() {
    return _current > _tokens.size() || peek().type == TokenType::END_OF_FILE;
}

Token Parser::advance() {
    if (!isAtEnd()) {
        ++_current;
    }
    return previous();
}

Token Parser::peek() {
    return _tokens[_current];
}

Token Parser::previous() {
    return _tokens[_current - 1];
}

Token Parser::consume(TokenType type, const std::string& message) {
    if (!match({type})) {
        auto err = error(peek(), message);
        throw err;
    }
    return previous();
}

ParseError Parser::error(Token token, const std::string& message) {
    errors::error(token, message);
    return ParseError();
}

void Parser::synchronize() {
    advance();

    while(!isAtEnd()) {
        if (previous().type == TokenType::SEMICOLON) return;

        switch (peek().type) {
            case TokenType::CLASS:
            case TokenType::FUN:
            case TokenType::VAR:
            case TokenType::FOR:
            case TokenType::IF:
            case TokenType::WHILE:
            case TokenType::PRINT:
            case TokenType::RETURN:
                return;
            default:
                break;
        }

        advance();
    }
}

std::shared_ptr<Expression> Parser::parseExpression() {
    try {
        auto expr = expression();
        return expr;
    } catch (ParseError error) {
    }
    return nullptr;
}

std::vector<std::shared_ptr<Statement>> Parser::parse() {
    try {
        std::vector<std::shared_ptr<Statement>> result;
        while (!isAtEnd()) {
            result.push_back(declaration());
        }
        return result;
    } catch (ParseError error) {
    }
    return {};
}

} // namespace syntax