#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "scanner.h"
#include "parser.h"
#include "astprinter.h"
#include "interpreter.h"
#include "resolver.h"
#include "expressions/expr.h"
#include "exception.h"

std::string read_file_contents(const std::string& filename);

int main(int argc, char *argv[]) {
    // Disable output buffering
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    if (argc < 3) {
        std::cerr << "Usage: ./your_program tokenize <filename>" << std::endl;
        return static_cast<int>(clox::error_code_t::UNKNOWN_COMMAND);
    }
    clox::error_code_t t_last_error = clox::error_code_t::OK;

    const std::string command = argv[1];

    if (command == "tokenize") {
        std::string file_contents = read_file_contents(argv[2]);
        clox::scanner_t t_scanner (file_contents);
        clox::tokenlist_t t_tokens = t_scanner.scanTokens();
        for (const auto& token: t_tokens) {
            std::string tokenrep = token.toString();
            std::cout << tokenrep << std::endl;
        }
        t_last_error = t_scanner.getLastError();
    }
    else if (command == "parse") {
        std::string file_contents = read_file_contents(argv[2]);
        clox::scanner_t t_scanner (file_contents);
        clox::tokenlist_t t_tokens = t_scanner.scanTokens();
        t_last_error = t_scanner.getLastError();
        if (t_last_error == clox::error_code_t::OK)
        {
            clox::expr_t_ptr expr;
            try {
                clox::parser_t t_parser (t_tokens);
                expr = t_parser.parse_expression();
                t_last_error = t_parser.getLastError();
                if (t_last_error != clox::error_code_t::OK) {
                    return static_cast<int>(t_last_error);
                }
                // DEBUG AST OUTPUT
                clox::AstPrinter astp;
                astp.print_ast (expr);
            }
            catch (clox::ParseError& e) {
                t_last_error = clox::error_code_t::COMPILE_ERROR;
                return static_cast<int>(t_last_error);
            }
            catch (clox::RuntimeError& e) {
                std::cerr << e.m_message << "\n[line " << e.m_token.m_line << "]" << std::endl;
                t_last_error = clox::error_code_t::COMPILE_ERROR;
                return static_cast<int>(t_last_error);
            }
        }
    } else if (command == "evaluate") {
        std::string file_contents = read_file_contents(argv[2]);
        clox::scanner_t t_scanner (file_contents);
        clox::tokenlist_t t_tokens = t_scanner.scanTokens();
        t_last_error = t_scanner.getLastError();
        if (t_last_error == clox::error_code_t::OK)
        {
            clox::expr_t_ptr expr;
            try {
                // DEBUG SYNTAX OUTPUT
                // for (const auto& token: t_tokens) {
                //     std::string tokenrep = token.toString();
                //     std::cout << tokenrep << std::endl;
                // }

                clox::parser_t t_parser (t_tokens);
                expr = t_parser.parse_expression();
                t_last_error = t_parser.getLastError();
                if (t_last_error != clox::error_code_t::OK) {
                    return static_cast<int>(t_last_error);
                }

                // DEBUG AST OUTPUT
                // clox::AstPrinter astp;
                // astp.print_ast (expr);
                // std::cout << std::endl;
            }
            catch (clox::ParseError& e) {
                t_last_error = clox::error_code_t::COMPILE_ERROR;
                return static_cast<int>(t_last_error);
            }
            catch (clox::RuntimeError& e) {
                std::cerr << e.m_message << "\n[line " << e.m_token.m_line << "]" << std::endl;
                t_last_error = clox::error_code_t::RUNTIME_ERROR;
                return static_cast<int>(t_last_error);
            }

            clox::interpreter_t t_interpreter;
            try {
                auto result = t_interpreter.evaluate (expr);
                std::cout << result->value << std::endl;
            }
            catch (clox::RuntimeError& e) {
                std::cerr << e.m_message << "\n[line " << e.m_token.m_line << "]" << std::endl;
                t_last_error = clox::error_code_t::RUNTIME_ERROR;
                return static_cast<int>(t_last_error);
            }
        }
    } else if (command == "run") {
        std::string file_contents = read_file_contents(argv[2]);
        clox::scanner_t t_scanner (file_contents);
        clox::tokenlist_t t_tokens = t_scanner.scanTokens();
        t_last_error = t_scanner.getLastError();
        if (t_last_error == clox::error_code_t::OK)
        {
            clox::statement_list_t program;
            try {
                // DEBUG SYNTAX OUTPUT
                // for (const auto& token: t_tokens) {
                //     std::string tokenrep = token.toString();
                //     std::cout << tokenrep << std::endl;
                // }

                clox::parser_t t_parser (t_tokens);
                program = t_parser.parse();
                t_last_error = t_parser.getLastError();
                if (t_last_error != clox::error_code_t::OK) {
                    return static_cast<int>(t_last_error);
                }
                
                // DEBUG AST OUTPUT
                // clox::AstPrinter astp;
                // astp.print_ast (program);
                // std::cout << std::endl;
            }
            catch (clox::RuntimeError& e) {
                std::cerr << e.m_message << "\n[line " << e.m_token.m_line << "]" << std::endl;
                t_last_error = clox::error_code_t::COMPILE_ERROR;
                return static_cast<int>(t_last_error);
            }

            clox::interpreter_t t_interpreter;
            clox::resolver_t t_resolver (t_interpreter);
            try {
                t_resolver.resolve (program); 
            }
            catch (clox::ParseError& e) {
                t_last_error = clox::error_code_t::COMPILE_ERROR;
                return static_cast<int>(t_last_error);
            }

            try {
                auto result = t_interpreter.interpret (program);
                std::cout << result << std::endl;
            }
            catch (clox::RuntimeError& e) {
                std::cerr << e.m_message << "\n[line " << e.m_token.m_line << "]" << std::endl;
                t_last_error = clox::error_code_t::RUNTIME_ERROR;
                return static_cast<int>(t_last_error);
            }
        }
    } else if (command == "dump") {
        std::string file_contents = read_file_contents(argv[2]);
        clox::scanner_t t_scanner (file_contents);
        clox::tokenlist_t t_tokens = t_scanner.scanTokens();
        t_last_error = t_scanner.getLastError();
        if (t_last_error == clox::error_code_t::OK)
        {
            clox::statement_list_t program;
            try {
                // DEBUG SYNTAX OUTPUT
                // for (const auto& token: t_tokens) {
                //     std::string tokenrep = token.toString();
                //     std::cout << tokenrep << std::endl;
                // }

                clox::parser_t t_parser (t_tokens);
                program = t_parser.parse();
                t_last_error = t_parser.getLastError();
                if (t_last_error != clox::error_code_t::OK) {
                    return static_cast<int>(t_last_error);
                }
                
                // DEBUG AST OUTPUT
                clox::AstPrinter astp;
                astp.print_ast (program);
                std::cout << std::endl;
            }
            catch (clox::RuntimeError& e) {
                std::cerr << e.m_message << "\n[line " << e.m_token.m_line << "]" << std::endl;
                t_last_error = clox::error_code_t::COMPILE_ERROR;
                return static_cast<int>(t_last_error);
            }

        }
    } else {
        std::cerr << "Unknown command: " << command << std::endl;
        return static_cast<int>(clox::error_code_t::UNKNOWN_COMMAND);
    }

    return static_cast<int>(t_last_error);
}

std::string read_file_contents(const std::string& filename) {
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
