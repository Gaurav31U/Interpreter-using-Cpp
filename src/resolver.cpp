#include "resolver.hpp"

#include <iostream>
#include <stdexcept>

void Resolver::begin_scope(){
    scopes.push(std::unordered_map<std::string, bool>());
}

void Resolver::end_scope(){
    if (!scopes.empty()){
        scopes.pop();
    }
}

void Resolver::declare(const std::string& name){
    if (scopes.empty()){
        return;
    }

    auto &top = scopes.top();
    if (top.find(name) != top.end()){
        std::cerr << "[line " << current_line << "] Error at '" << name << "': " << "Already a variable with this name in this scope." << std::endl;
        syntax_error = true;
        return;
    }
    top[name] = false;
}

void Resolver::define(const std::string& name){
    if (scopes.empty()){
        return;
    }
    scopes.top()[name] = true;
}

void Resolver::resolve(Expr* node){
    node->accept(*this);
}

void Resolver::resolve(Stmt* node){
    node->accept(*this);
}

void Resolver::resolve_stmt(std::vector<std::unique_ptr<Stmt>> &node){
    for (int i=0; i<node.size(); i++){
        resolve(node[i].get());
    }
}

void Resolver::resolve_local(Expr *node, const std::string& name){
    auto stack = scopes;
    int depth = 0;

    while (!stack.empty()){
        auto& current_scope = stack.top();
        if (current_scope.find(name) != current_scope.end()) {
            interpreter->resolve(node, depth);
            return;
        }
        stack.pop();
        depth++;
    }
}

void Resolver::visitBinaryNode(BinaryNode* node){
    resolve(node->left.get());
    resolve(node->right.get());
}
    
void Resolver::visitUnaryNode(UnaryNode* node){
    resolve(node->right.get());
}

void Resolver::visitLiteralNode(LiteralNode* node){
    return;
}

void Resolver::visitGroupNode(GroupNode* node){
    resolve(node->expression.get());
}

void Resolver::visitAssignVar(AssignVar* stmt){
    resolve(stmt->value.get());
    resolve_local(stmt->value.get(), stmt->name);
}

void Resolver::visitLogical(Logical* stmt){
    resolve(stmt->left.get());
    resolve(stmt->right.get());
}

void Resolver::visitFunctionCall(FunctionCall* stmt){
    resolve(stmt->callee.get());
    for (int i=0; i<stmt->arguments.size(); i++){
        resolve(stmt->arguments[i].get());
    }
}

void Resolver::visitExpressionStmt(ExpressionStmt* stmt){
    resolve(stmt->expression.get());
}

void Resolver::visitPrintStmt(PrintStmt* stmt){
    resolve(stmt->expression.get());
}

void Resolver::visitVarDecl(VarDecl* stmt){
    declare(stmt->name);
    current_line = stmt->line;
    if (stmt->initializer != nullptr){
        resolve(stmt->initializer.get());
    }
    define(stmt->name);
}

void Resolver::visitBlock(BlockNode* stmt){
    begin_scope();

    for (int i=0; i<stmt->block.size(); i++){
        resolve(stmt->block[i].get());
    }
    end_scope();
}

void Resolver::visitIfStmt(IfNode* stmt){
    resolve(stmt->condition.get());
    resolve(stmt->branch.get());

    if (stmt->else_branch != nullptr){
        resolve(stmt->else_branch.get());
    }
}

void Resolver::visitWhileStmt(WhileStmt* stmt){
    resolve(stmt->condition.get());
    resolve(stmt->body.get());
}

void Resolver::visitFunction(Function* stmt){
    declare(stmt->name);
    define(stmt->name);
    current_line = stmt->line;
    resolve_function(stmt, FunctionType::FUNCTION);
}

void Resolver::visitFunctionReturn(FunctionReturn* stmt){
    if (function_type == FunctionType::NONE){
        std::cerr << "[line " << stmt->line << "] Error at 'return': Can't return from top-level code." << std::endl;
        syntax_error = true;
        return;
    }

    if (stmt->value != NULL){
        if (function_type == FunctionType::INITIALIZER) {
            std::cerr << "[line " << stmt->line << "] Can't return a value from an initializer." << std::endl;
            syntax_error = true;
            return;
        }
        resolve(stmt->value.get());
    }
}

void Resolver::visitForStmt(ForStmt* stmt){
    begin_scope();
    if (stmt->initializer) {
        resolve(stmt->initializer.get());
    }
    if (stmt->condition) {
        resolve(stmt->condition.get());
    }
    if (stmt->increment) {
        resolve(stmt->increment.get());
    }
    if (stmt->body) {
        resolve(stmt->body.get());
    }
    end_scope();
}

void Resolver::visitVariableExpr(Variable* expr){
    if (!scopes.empty() && scopes.top().find(expr->name) != scopes.top().end() &&
        scopes.top()[expr->name] == false) {
        std::cerr << "[line " << expr->line << "] Error at '" << expr->name << "' : " << "Can't read local variable in its own initializer." << std::endl;
        syntax_error = true;
    }
    resolve_local(expr, expr->name);
}

void Resolver::resolve_function(Function* stmt, FunctionType function){
    FunctionType enclosing_function = function_type;
    ClassType enclosing_class = class_type;
    function_type = function;
    
    begin_scope();

    for (int i=0; i<stmt->arguments.size(); i++){
        declare(stmt->arguments[i]);
        define(stmt->arguments[i]);
    }

    for (int i=0; i<stmt->body.size(); i++){
        resolve(stmt->body[i].get());
    }

    end_scope();
    function_type = enclosing_function;
    class_type = enclosing_class;
}

void Resolver::visitClassStmt(ClassStmt *stmt){
    ClassType enclosing = class_type;
    class_type = ClassType::CLASS_;

    declare(stmt->name);
    define(stmt->name);

    // If a class tries to inherit itself
    if (stmt->superclass != nullptr){
        Variable* superVar = dynamic_cast<Variable*>(stmt->superclass.get());
        if (superVar) {
            if (stmt->name == superVar->name){
                std::cerr << "[line " << superVar->line << "] A class can't inherit from itself." << std::endl;
                syntax_error = true;
                return;
            }
        }
    }

    if (stmt->superclass != nullptr){
        class_type = ClassType::SUBCLASS;
        resolve(stmt->superclass.get());
    }
    
    if (stmt->superclass != nullptr){
        begin_scope();
        scopes.top()["super"] = true;
    }

    begin_scope();
    scopes.top()["this"] = true;

    for (int i=0; i<stmt->methods.size(); i++){
        FunctionType type = FunctionType::METHOD;
        if (stmt->methods[i]->name == "init"){
            type = FunctionType::INITIALIZER; 
        }
        resolve_function(stmt->methods[i].get(), type);
    }
    end_scope();

    if (stmt->superclass != nullptr){
        end_scope();
    }
    class_type = enclosing;
}

void Resolver::visitGetExpr(GetExpr* expr){
    resolve(expr->object.get());
}

void Resolver::visitSetExpr(SetExpr* expr){
    resolve(expr->value.get());
    resolve(expr->object.get());
}

void Resolver::visitThisExpr(ThisExpr* expr){    
    if (class_type == ClassType::CLASS_NONE){
        std::cerr << "[line " << expr->line << "] Can't use 'this' outside of a class." << std::endl;
        syntax_error = true;
        return;
    }
    resolve_local(expr, expr->keyword);
}

void Resolver::visitSuperExpr(SuperExpr* expr){
    if (class_type == ClassType::CLASS_NONE){
        std::cerr << "[line " << expr->line << "] Error at 'super': Can't use 'super' outside of a class." << std::endl;
        syntax_error = true;
        return;
    } else if (class_type != ClassType::SUBCLASS){
        std::cerr << "[line " << expr->line << "] Error at 'super': Can't use 'super' in a class with no superclass." << std::endl;
        syntax_error = true;
        return;
    }
    resolve_local(expr, expr->keyword);
}