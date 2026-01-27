#include "Lox.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <variant>
#include <vector>

#include "Scanner.hpp"
#include "Parser.hpp"
#include "PrintVisitor.hpp"
#include "Interpreter.hpp"
#include "Resolver.hpp"

static std::string read_file_contents(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error reading file: " << filename << std::endl;
        std::exit(1);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    return buffer.str();
}

void Lox::runTokens(const std::string& input) {
    // std::cout << input << std::endl;
    Scanner scanner(input);
    std::list<Token> tokens = scanner.scanTokens();
    for (const Token& token : tokens) {
        std::cout << token.toString() << std::endl;
    }
}

void Lox::runFileTokens(const std::string& filename) {
    std::string contents = read_file_contents(filename);
    // std::cout << "Running file: " << filename << std::endl;
    runTokens(contents);
    if (_hadError) {
        std::exit(65);
    }
}

void Lox::runPromptTokens() {
    std::string line;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, line);
        if (line.empty()) {
            break;
        }
        runTokens(line);
        _hadError = false;
    }
}

void Lox::runParse(const std::string& input) {
    Scanner scanner(input);
    std::list<Token> tokens = scanner.scanTokens();
    std::vector<Token> tokensV;
    std::copy(tokens.begin(), tokens.end(), std::back_inserter(tokensV));
    syntax::Parser parser(tokensV);
    auto parsedExpr = parser.parseExpression();
    if (parsedExpr != nullptr) {
        std::cout << std::visit(PrintVisitor{}, *parsedExpr) << std::endl;
    }
}

void Lox::runFileParse(const std::string& filename) {
    std::string contents = read_file_contents(filename);
    runParse(contents);
    if (_hadError) {
        std::exit(65);
    }
}

void Lox::runPromptParse() {
    std::string line;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, line);
        if (line.empty()) {
            break;
        }
        runParse(line);
        _hadError = false;
    }
}

void Lox::runEval(const std::string& input) {
    Scanner scanner(input);
    std::list<Token> tokens = scanner.scanTokens();
    std::vector<Token> tokensV;
    std::copy(tokens.begin(), tokens.end(), std::back_inserter(tokensV));
    syntax::Parser parser(tokensV);
    std::cerr << "Evaluating 2" << std::endl;
    auto parsedExpression = parser.parseExpression();
    std::cerr << "Evaluating 3" << std::endl;
    if (_hadError || parsedExpression == nullptr) {
        exit(65);
    }
    auto stmt = std::make_shared<syntax::Statement>(syntax::PrintStatement{parsedExpression});
    eval::Interpreter interpreter;
    interpreter.interpret({stmt});
}

void Lox::runFileEval(const std::string& filename) {
    std::string contents = read_file_contents(filename);
    runEval(contents);
    if (_hadRuntimeError) {
        std::exit(70);
    }
}

void Lox::runPromptEval() {
    std::string line;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, line);
        if (line.empty()) {
            break;
        }
        runEval(line);
        _hadRuntimeError = false;
    }
}

void Lox::run(const std::string& input) {
    Scanner scanner(input);
    std::list<Token> tokens = scanner.scanTokens();
    std::vector<Token> tokensV;
    std::copy(tokens.begin(), tokens.end(), std::back_inserter(tokensV));
    syntax::Parser parser(tokensV);
    auto parsedStatements = parser.parse();
    if (_hadError) {
        exit(65);
    }

    eval::Interpreter interpreter;
    eval::Resolver resolver(&interpreter);
    resolver.resolve(parsedStatements);
    if (_hadError) {
        exit(65);
    }

    interpreter.interpret(parsedStatements);
}

void Lox::runFile(const std::string& filename) {
    std::string contents = read_file_contents(filename);
    run(contents);
    if (_hadRuntimeError) {
        std::exit(70);
    }
}

void Lox::runPrompt() {
    std::string line;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, line);
        if (line.empty()) {
            break;
        }
        run(line);
        _hadRuntimeError = false;
    }
}