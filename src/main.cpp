#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "helper.hpp"
#include "scanner.hpp"
#include "nodes/expr.hpp"
#include "parser/parser.hpp"
#include "parser/ASTPrinter.hpp"
#include "interpreter.hpp"

#define SYNTAX_ERROR 65
#define RUNTIME_ERROR 70

int main(int argc, char *argv[]) {
    // Disable output buffering
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    if (argc < 3) {
        std::cerr << "Usage: ./your_program tokenize <filename>" << std::endl;
        return 1;
    }

    const std::string command = argv[1];
    std::string file_contents = read_file_contents(argv[2]);

    int syntax_error = 0;
    int runtime_error = 0;
    Scanner *scanner = new Scanner();
    scanner->handle_characters(file_contents);
    scanner->add_token(EOF_, "", 0); // For EOF
    std::vector<Token> tokens = scanner->get_token();

    Parser parser(tokens);

    if (command == "tokenize") {
        syntax_error = scanner->output();        
    } else if (command == "parse"){
        if (tokens.size() == 1){
            return SYNTAX_ERROR;
        }

        auto ast = parser.expression();

        if (ast == nullptr || parser.get_error()){
            return SYNTAX_ERROR; 
        }

        ASTPrinter printer;
        ast->accept(printer);
        std::cout << std::endl;

        // syntax_error = ast_tree->run_parse(ast_tree->expression());
    } else if (command == "evaluate"){
        auto ast = parser.expression();
        Interpreter eval;
        EvaluateData result = eval.evaluate(ast);
        if (eval.runtime_error){
            return RUNTIME_ERROR;
        }
        eval.print_result(result);
    } else if (command == "run"){
        auto ast_tree = parser.program();
        if (parser.get_error() || ast_tree.empty()){
            return SYNTAX_ERROR;
        }
        Interpreter interpreter;
        runtime_error = interpreter.handle_statements(ast_tree);
    } else {
        std::cerr << "Unknown command: " << command << std::endl;
        return 1;
    }

    delete scanner;

    if (syntax_error || runtime_error == -1){
        return SYNTAX_ERROR;
    } else if (runtime_error == 1){
        return RUNTIME_ERROR;
    }

    return 0;
}
