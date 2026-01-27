#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "Lox.hpp"
#include "Expression.hpp"
#include "PrintVisitor.hpp"

int main(int argc, char *argv[]) {
    // Disable output buffering
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    // You can use print statements as follows for debugging, they'll be visible when running tests.
    // std::cerr << "Logs from your program will appear here!" << std::endl;

    if (argc < 3) {
        std::cerr << "Usage: ./your_program tokenize <filename>" << std::endl;
        return 1;
    }

    const std::string command = argv[1];

    if (command == "tokenize") {
        Lox::getInstance().runFileTokens(argv[2]);
    } else if (command == "parse_test") {
        syntax::BinaryExpression expr;
        syntax::LiteralExpression l1 = syntax::LiteralExpression{"1", Literal(1.0)};
        syntax::LiteralExpression l2 = syntax::LiteralExpression{"2.000", Literal(2.0)};
        syntax::Expression el1 = l1;
        syntax::Expression el2 = l2;
        expr.left = std::make_shared<syntax::Expression>(el1);
        expr.right = std::make_shared<syntax::Expression>(el2);
        expr.op = Token{TokenType::PLUS, "+", nullptr, 0};
        syntax::Expression expr2 = expr;
        std::string result = std::visit(PrintVisitor(), expr2);
        std::cout << result << std::endl;
    } else if (command == "parse") {
        Lox::getInstance().runFileParse(argv[2]);
    } else if (command == "evaluate") {
        std::cerr << "Evaluating" << std::endl;
        Lox::getInstance().runFileEval(argv[2]);
    } else if (command == "run") {
        Lox::getInstance().runFile(argv[2]);
    } else {
        std::cerr << "Unknown command: " << command << std::endl;
        return 1;
    }

    return 0;
}
