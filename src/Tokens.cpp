#include "Tokens.hpp"
#include <unordered_map>

static const std::unordered_map<TokenType, std::string> TOKEN_TYPE_STRINGS = {
    {TokenType::LEFT_PAREN, "LEFT_PAREN"},
    {TokenType::RIGHT_PAREN, "RIGHT_PAREN"},
    {TokenType::LEFT_BRACE, "LEFT_BRACE"},
    {TokenType::RIGHT_BRACE, "RIGHT_BRACE"},
    {TokenType::COMMA, "COMMA"},
    {TokenType::DOT, "DOT"},
    {TokenType::MINUS, "MINUS"},
    {TokenType::PLUS, "PLUS"},
    {TokenType::SEMICOLON, "SEMICOLON"},
    {TokenType::SLASH, "SLASH"},
    {TokenType::STAR, "STAR"},
    {TokenType::BANG, "BANG"},
    {TokenType::BANG_EQUAL, "BANG_EQUAL"},
    {TokenType::EQUAL, "EQUAL"},
    {TokenType::EQUAL_EQUAL, "EQUAL_EQUAL"},
    {TokenType::GREATER, "GREATER"},
    {TokenType::GREATER_EQUAL, "GREATER_EQUAL"},
    {TokenType::LESS, "LESS"},
    {TokenType::LESS_EQUAL, "LESS_EQUAL"},
    {TokenType::IDENTIFIER, "IDENTIFIER"},
    {TokenType::STRING, "STRING"},
    {TokenType::NUMBER, "NUMBER"},
    {TokenType::AND, "AND"},
    {TokenType::CLASS, "CLASS"},
    {TokenType::ELSE, "ELSE"},
    {TokenType::FALSE, "FALSE"},
    {TokenType::FUN, "FUN"},
    {TokenType::FOR, "FOR"},
    {TokenType::IF, "IF"},
    {TokenType::NIL, "NIL"},
    {TokenType::OR, "OR"},
    {TokenType::PRINT, "PRINT"},
    {TokenType::RETURN, "RETURN"},
    {TokenType::SUPER, "SUPER"},
    {TokenType::THIS, "THIS"},
    {TokenType::TRUE, "TRUE"},
    {TokenType::VAR, "VAR"},
    {TokenType::WHILE, "WHILE"},
    {TokenType::END_OF_FILE, "EOF"}
};

// Does not use lexeme, does not cover edge cases in numbers.
std::string literalToString(const std::string& lexeme, const Literal& literal) {
    std::string literalString = "nil";
    if (std::holds_alternative<bool>(literal)) {
        return std::get<bool>(literal) ? "true" : "false";
    } else if (std::holds_alternative<double>(literal)) {
        size_t precision = 1;
        size_t dotIndex = lexeme.find('.');
        bool hasFraction = dotIndex != std::string::npos;
        if (hasFraction) {
            precision = lexeme.length() - dotIndex - 1;
        }
        std::stringstream ss;
        ss << std::fixed << std::setprecision(precision) << std::get<double>(literal);
        literalString = ss.str();
        while (hasFraction && literalString[literalString.size() - 2] != '.' && literalString.back() == '0') {
            literalString.pop_back();
        }
    } else if (std::holds_alternative<std::string>(literal)) {
        return std::get<std::string>(literal);
    }
    return literalString;
}

std::string Token::literalToString() const {
    std::string literalString = "null";
    if (std::holds_alternative<bool>(literal)) {
        return std::get<bool>(literal) ? "true" : "false";
    } else if (std::holds_alternative<double>(literal)) {
        size_t precision = 1;
        size_t dotIndex = lexeme.find('.');
        bool hasFraction = dotIndex != std::string::npos;
        if (hasFraction) {
            precision = lexeme.length() - dotIndex - 1;
        }
        std::stringstream ss;
        ss << std::fixed << std::setprecision(precision) << std::get<double>(literal);
        literalString = ss.str();
        while (hasFraction && literalString[literalString.size() - 2] != '.' && literalString.back() == '0') {
            literalString.pop_back();
        }
    } else if (std::holds_alternative<std::string>(literal)) {
        return std::get<std::string>(literal);
    }
    return literalString;
}

std::string Token::toString() const {
    std::stringstream ss;
    std::string tokenTypeString = "UNKNOWN";
    if (TOKEN_TYPE_STRINGS.count(type)) {
        tokenTypeString = TOKEN_TYPE_STRINGS.at(type);
    }
    ss << tokenTypeString << " " << lexeme << " " << literalToString();
    return ss.str();
}