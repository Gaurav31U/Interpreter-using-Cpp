#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <sstream>

static std::vector<std::string> EXPRESSION_IMPORTS = {
    "<list>",
    "<memory>",
    "<string>",
    "<variant>",
    "\"Tokens.hpp\""
};

static std::vector<std::string> EXPRESSIONS = {
    "Assign : Token name, Expression value",
    "Binary : Expression left, Token op, Expression right",
    "Call : Expression callee, Token paren, std::list<std::shared_ptr<Expression>> arguments",
    "Get : Expression object, Token name",
    "Unary : Token op, Expression right",
    "Literal : std::string lexeme, Literal value",
    "Grouping : Expression expression",
    "Set : Expression object, Token name, Expression value",
    "Super : Token keyword, Token method",
    "This : Token keyword",
    "Variable : Token name",
    "Logical : Expression left, Token op, Expression right"
};

static std::vector<std::string> STATEMENT_IMPORTS = {
    "<memory>",
    "<string>",
    "<variant>",
    "<list>",
    "\"Expression.hpp\""
};

static std::vector<std::string> STATEMENTS = {
    "Expr : Expression expression",
    "Class : Token name, std::shared_ptr<VariableExpression> superclass, std::list<FunctionStatement> methods",
    "Function : Token name, std::list<Token> params, std::list<std::shared_ptr<Statement>> body",
    "Print : Expression expression",
    "Var : Token name, Expression initializer",
    "Block : std::list<std::shared_ptr<Statement>> statements",
    "If : Expression condition, Statement thenBranch, Statement elseBranch",
    "Return : Token keyword, Expression value",
    "While : Expression condition, Statement body"
};

using Field = std::pair<std::string, std::string>;

struct ClassInfo {
    std::string className;
    std::vector<Field> fields;
};

static ClassInfo parseClassInfo(const std::string &baseName, const std::string &type) {
    ClassInfo info;
    info.className = type.substr(0, type.find(" : ")) + baseName;
    std::string fields = type.substr(type.find(" : ") + 3);
    size_t i = 0;
    while (i < fields.size()) {
        size_t space = fields.find(" ", i);
        std::string type = fields.substr(i, space - i);
        size_t comma = fields.find(", ", space);
        if (comma == std::string::npos) {
            comma = fields.size();
        }
        std::string name = fields.substr(space + 1, comma - (space + 1));
        if (type == "Expression" || type == "Statement") {
            type = "std::shared_ptr<" + type + ">";
        }
        info.fields.push_back({type, name});
        i = comma + 2;
    }
    return info;
}

static void defineAst(const std::string &outputDirectory, const std::string &baseName, const std::vector<std::string> &types, const std::vector<std::string>& imports) {
    std::vector<ClassInfo> infos;
    for (const auto &type : types) {
        infos.push_back(parseClassInfo(baseName, type));
    }

    std::string path = outputDirectory + "/" + baseName + ".hpp";
    std::ofstream ofs(path);
    ofs << "#pragma once" << std::endl;

    // Imports
    for (const auto& import : imports) {
        ofs << "#include " << import << std::endl;
    }
    ofs << std::endl;

    ofs << "namespace syntax {" << std::endl << std::endl;

    // Forward declarations
    for (const auto &info : infos) {
        ofs << "struct " << info.className << ";" << std::endl;
    }
    ofs << std::endl;

    // Base Variant
    ofs << "using " << baseName << " = std::variant<";
    for (size_t i = 0; i < infos.size(); ++i) {
        ofs << infos[i].className;
        if (i < infos.size() - 1) {
            ofs << ", ";
        }
    }
    ofs << ">;" << std::endl << std::endl;

    // Subclass definitions
    for (const auto &info : infos) {
        ofs << "struct " << info.className << " {" << std::endl;
        for (const auto &field : info.fields) {
            ofs << "    " << field.first << " " << field.second << ";" << std::endl;
        }
        ofs << "};" << std::endl << std::endl;
    }

    ofs << "} // namespace syntax" << std::endl;
}

int main(int argc, char *argv[]) {
    // Disable output buffering
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    // You can use print statements as follows for debugging, they'll be visible when running tests.
    // std::cerr << "Logs from your program will appear here!" << std::endl;

    if (argc < 2) {
        std::cerr << "Usage: ./generate.sh <directory>" << std::endl;
        return 64;
    }

    const std::string directory = argv[1];

    defineAst(directory, "Expression", EXPRESSIONS, EXPRESSION_IMPORTS);
    defineAst(directory, "Statement", STATEMENTS, STATEMENT_IMPORTS);

    return 0;
}