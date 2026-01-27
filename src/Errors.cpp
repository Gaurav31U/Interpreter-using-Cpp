#include "Errors.hpp"

#include "Lox.hpp"
#include "Interpreter.hpp"

namespace errors {

void report(int line, const std::string& where, const std::string& message) {
    Lox::getInstance().setError(true);
    std::cerr << "[line " << line << "] Error" << where << ": " << message << std::endl;
}

void error(int line, const std::string& message) {
    report(line, "", message);
}

void error(Token token, const std::string& message) {
    if (token.type == TokenType::END_OF_FILE) {
        report(token.line, " at end", message);
    } else {
        report(token.line, " at '" + token.lexeme + "'", message);
    }
}

void runtimeError(const eval::RuntimeError& runtimeError) {
    std::cerr << runtimeError.message << std::endl << "[line " << runtimeError.token.line << "]" << std::endl;
    Lox::getInstance().setRuntimeError(true);
}

} // namespace errors
