#include "Scanner.hpp"
#include "Errors.hpp"
#include <unordered_map>

static bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

static bool isAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

static bool isWordStart(char c) {
    return isAlpha(c) || c == '_';
}

static bool isWordChar(char c) {
    return isWordStart(c) || isDigit(c);
}

static const std::unordered_map<std::string, TokenType> KEYWORDS = {
    {"and", TokenType::AND},
    {"class", TokenType::CLASS},
    {"else", TokenType::ELSE},
    {"false", TokenType::FALSE},
    {"for", TokenType::FOR},
    {"fun", TokenType::FUN},
    {"if", TokenType::IF},
    {"nil", TokenType::NIL},
    {"or", TokenType::OR},
    {"print", TokenType::PRINT},
    {"return", TokenType::RETURN},
    {"super", TokenType::SUPER},
    {"this", TokenType::THIS},
    {"true", TokenType::TRUE},
    {"var", TokenType::VAR},
    {"while", TokenType::WHILE}
};

Scanner::Scanner(const std::string& source) : _source(source) {}

Scanner::~Scanner() {}

bool Scanner::isAtEnd() {
    return _current >= _source.length();
}

char Scanner::advance() {
    return _source[_current++];
}

void Scanner::addToken(TokenType type) {
    std::string text = _source.substr(_start, _current - _start);
    _tokens.push_back(Token{type, text, Literal(), _line});
}

void Scanner::addToken(TokenType type, Literal literal) {
    std::string text = _source.substr(_start, _current - _start);
    _tokens.push_back(Token{type, text, literal, _line});
}

bool Scanner::match(char expected) {
    if (isAtEnd()) return false;
    if (_source[_current] != expected) return false;
    _current++;
    return true;
}

char Scanner::peek() {
    if (isAtEnd()) return '\0';
    return _source[_current];
}

char Scanner::peekNext() {
    if (_current + 1 >= _source.length()) return '\0';
    return _source[_current + 1];
}

void Scanner::parseString() {
    while (peek() != '"' && !isAtEnd()) {
        if (peek() == '\n') ++_line;
        advance();
    }

    if (isAtEnd()) {
        errors::error(_line, "Unterminated string.");
        return;
    }

    advance();
    std::string value = _source.substr(_start + 1, _current - _start - 2);
    addToken(TokenType::STRING, value);
}

void Scanner::parseNumber() {
    while (isDigit(peek())) advance();

    if (peek() == '.' && isDigit(peekNext())) {
        advance();

        while (isDigit(peek())) advance();
    }

    addToken(TokenType::NUMBER, std::stod(_source.substr(_start, _current - _start)));
}

void Scanner::parseIdentifier() {
    while (isWordChar(peek())) advance();

    std::string text = _source.substr(_start, _current - _start);
    TokenType type = TokenType::IDENTIFIER;
    if (KEYWORDS.find(text) != KEYWORDS.end()) {
        type = KEYWORDS.at(text);
    }
    addToken(type);
}


void Scanner::scanToken() {
    char c = advance();
    switch (c) {
        case '(':
            addToken(TokenType::LEFT_PAREN);
            break;
        case ')':
            addToken(TokenType::RIGHT_PAREN);
            break;
        case '{':
            addToken(TokenType::LEFT_BRACE);
            break;
        case '}':
            addToken(TokenType::RIGHT_BRACE);
            break;
        case ',':
            addToken(TokenType::COMMA);
            break;
        case '.':
            addToken(TokenType::DOT);
            break;
        case '-':
            addToken(TokenType::MINUS);
            break;
        case '+':
            addToken(TokenType::PLUS);
            break;
        case ';':
            addToken(TokenType::SEMICOLON);
            break;
        case '*':
            addToken(TokenType::STAR);
            break;
        case '!':
            addToken(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG);
            break;
        case '=':
            addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL);
            break;
        case '<':
            addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
            break;
        case '>':
            addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
            break;
        case '/':
            if (match('/')) {
                while (peek() != '\n' && !isAtEnd()) advance();
            } else {
                addToken(TokenType::SLASH);
            }
            break;
        case ' ':
        case '\r':
        case '\t':
            break;
        case '\n':
            ++_line;
            break;
        case '"':
            parseString();
            break;
        default:
            if (isDigit(c)) {
                parseNumber();
            } else if (isWordStart(c)) {
                parseIdentifier();
            } else {
                std::string message = "Unexpected character: " + std::string(1, c);
                errors::error(_line, message);
            }
            break;
    }
}

std::list<Token> Scanner::scanTokens() {
    while (!isAtEnd()) {
        _start = _current;
        scanToken();
    }
    _tokens.push_back(Token{TokenType::END_OF_FILE, "", Literal(), _line});
    return _tokens;
}