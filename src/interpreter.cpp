#include "interpreter.hpp"
#include "helper.hpp"
#include "resolver.hpp"

#include <cmath>
#include <chrono>
#include <iomanip>
#include <unordered_map>

void Interpreter::print_num_runtime_error(int line){
    // Runtime error only prints once
    if (!runtime_error){
        std::cerr << "Operator must be a number." << std::endl;
        std::cerr << "[line " << line << "]" << std::endl;
        runtime_error = true;
    }
}

void Interpreter::print_function_runtime_error(int line){
    // Runtime error only prints once
    if (!runtime_error){
        std::cerr << "Can only call functions and classes." << std::endl;
        std::cerr << "[line " << line << "]" << std::endl;
        runtime_error = true;
    }
}

EvaluateData Interpreter::nil_data(){
    EvaluateData data;
    data.type = NIL;
    data.line = 0;
    return data;
}

bool Interpreter::is_truthy(EvaluateData data){
    switch (data.type) {
        case NIL:
            return false;
        case BOOLEAN:{
            std::string str = std::get<std::string>(data.value);
            return (str == "true"); 
        } default:
            return true; // Everything else is truthy (numbers, strings, etc.)
    }
}

EvaluateData Interpreter::evaluate(std::unique_ptr<Expr>& node){
    return node->accept(*this);
}

EvaluateData Interpreter::visitBinaryNode(BinaryNode* node) {
    EvaluateData left = evaluate(node->left);
    EvaluateData right = evaluate(node->right);
    EvaluateData data;

    switch (node->op_type){
        case PLUS: {
            if (left.type == NUMBER && right.type == NUMBER){
                data.value = std::get<double>(left.value) + std::get<double>(right.value);
                data.type = NUMBER;
            } else if (left.type == STRING && right.type == STRING) {
                data.value = std::get<std::string>(left.value) + std::get<std::string>(right.value);
                data.type = STRING;
            } else {
                if (!runtime_error){
                    std::cerr << "Operands must be two numbers or two strings." << std::endl;
                    std::cerr << "[line " << left.line << "]" << std::endl;
                    runtime_error = true;
                }
                return nil_data();
            }
            return data;
        } 
        case MINUS:
        case STAR:
        case SLASH: {
            if (left.type != NUMBER || right.type != NUMBER){
                print_num_runtime_error(node->line);
                return nil_data();
            }

            if (node->op_type == MINUS){
                double result = std::get<double>(left.value) - std::get<double>(right.value);
                data.value = result;
            } else if (node->op_type == STAR){
                data.value = std::get<double>(left.value) * std::get<double>(right.value);
            } else {
                int left_val = std::get<double>(right.value);
                if (left_val == 0){
                    data.value = (double) 0;
                } else {
                    data.value = std::get<double>(left.value) / std::get<double>(right.value);
                }
            }

            data.line = left.line;
            data.type = NUMBER;
            return data;
        }
        case BANG_EQUAL: 
        case EQUAL_EQUAL: {
            if (left.type == NUMBER && right.type == NUMBER){
                int left_num = std::get<double>(left.value);
                int right_num = std::get<double>(right.value);

                if (node->op_type == EQUAL_EQUAL){
                    data.value = (left_num == right_num)? std::string("true") : std::string("false");
                } else {
                    data.value = (left_num != right_num)? std::string("true") : std::string("false");
                }
                data.line = left.line;
            } else if (left.type == STRING && right.type == STRING || left.type == BOOLEAN && right.type == BOOLEAN){
                std::string left_str = std::get<std::string>(left.value);
                std::string right_str = std::get<std::string>(right.value);
                
                if (node->op_type == EQUAL_EQUAL){
                    data.value = (left_str == right_str)? std::string("true") : std::string("false");
                } else {
                    data.value = (left_str != right_str)? std::string("true") : std::string("false");
                }
                data.line = left.line;
            } else {
                data.value = std::string("false");
            }
            data.type = BOOLEAN;
            return data;
        }
        case GREATER:
        case GREATER_EQUAL:
        case LESS:
        case LESS_EQUAL: {
            if (left.type != NUMBER || right.type != NUMBER){
                print_num_runtime_error(left.line);
                return nil_data();
            }

            int left_num = std::get<double>(left.value);
            int right_num = std::get<double>(right.value);

            switch(node->op_type){
                case GREATER:
                    data.value = (left_num > right_num)? std::string("true") : std::string("false");
                    break;
                case GREATER_EQUAL:
                    data.value = (left_num >= right_num)? std::string("true") : std::string("false");
                    break;
                case LESS:
                    data.value = (left_num < right_num)? std::string("true") : std::string("false");
                    break;
                case LESS_EQUAL:
                    data.value = (left_num <= right_num)? std::string("true") : std::string("false");
                    break;
            }

            data.line = left.line;
            data.type = BOOLEAN;
            return data;
        }
    }
    return data;
}

EvaluateData Interpreter::visitUnaryNode(UnaryNode* node) {
    EvaluateData right = evaluate(node->right);
    EvaluateData data;

    if (node->op_type == MINUS){
        if (right.type != NUMBER){
            runtime_error = true;
            return nil_data();
        }
        double num = std::get<double>(right.value) * -1;
        data.value = num;
        data.type = NUMBER;
        data.line = right.line;
    } else {
        if (is_truthy(right)){ // If it is a boolean, negate it
            data.value = std::string("false");
        } else {
            data.value = std::string("true");
        }
        data.type = BOOLEAN;
        data.line = right.line;
    }
    return data;
}

EvaluateData Interpreter::visitLiteralNode(LiteralNode* node) {
    EvaluateData data;
    switch (node->type){
        case NUMBER:
            data.value = std::stod(node->data);
            data.line = node->line;
            data.type = node->type;
            return data;
        case STRING:
        case TRUE:
        case FALSE:
        case NIL:
            data.value = node->data;
            data.line = node->line;
            if (node->type == STRING){
                data.type = STRING;
            } else if (node->type == TRUE || node->type == FALSE){
                data.type = BOOLEAN;
            } else {
                data.type = NIL;
            }
            return data;
        case IDENTIFIER: { // For functions and variables
            auto it = locals.find(node);
            if (it != locals.end()) {
                return env->get_at(it->second, node->data);
            }

            EvaluateData var = global->get(node->data);
            if ((var.type == NIL) && !runtime_error){
                EvaluateData error_data;
                error_data.type = NIL;
                error_data.value = node->data;
                error_data.line = node->line;
                runtime_error = true;
                return error_data;
            }
            return var;
        }
    }
    return data;
}

EvaluateData Interpreter::visitGroupNode(GroupNode* node) {
    return node->expression->accept(*this);
}

void Interpreter::print_result(EvaluateData data){
    if (runtime_error){
        return;
    }
    switch(data.type){
        case STRING:
            print_data_value(data);
            break;
        case NUMBER:
            std::visit([](auto&& value) {
                using T = std::decay_t<decltype(value)>;
                if constexpr (std::is_same_v<T, double>){
                    if (std::abs(value - std::round(value)) < 1e-9) {
                        std::cout << static_cast<long long>(std::round(value)) << std::endl;
                    } else {
                        if (std::abs(value) >= 1e6) {
                            std::cout << std::fixed << std::setprecision(6) << value << std::endl;
                        } else {
                            std::cout << value << std::endl;
                        }
                    }
                } else {
                    std::cout << value << std::endl;
                }
            }, data.value);
            break;
        case BOOLEAN:
            std::visit([](auto&& value) {
                using T = std::decay_t<decltype(value)>;
                if constexpr (std::is_same_v<T, bool>){
                    std::cout << (value ? "true" : "false") << std::endl;
                } else {
                    std::cout << value << std::endl;
                }
            }, data.value);
            break;
        case NIL:
            std::cout << "nil" << std::endl;
            break;
    }
}

EvaluateData Interpreter::visitExpressionStmt(ExpressionStmt* stmt){
    EvaluateData data = evaluate(stmt->expression);
    return data;
}

EvaluateData Interpreter::visitPrintStmt(PrintStmt* stmt){
    EvaluateData data = evaluate(stmt->expression);
    if (data.type == FUN){
        std::cout << "<fn " << data.function_value->name() << ">" << std::endl;
    } else if (data.type == CLASS){
        if (data.instance){
            std::cout << data.instance->toString() << std::endl;
        } else {
            print_data_value(data);
        }
    } else if (data.type == NIL){
        // std::visit([](auto&& value) {
        //     std::cerr << "Undefined variable '" << value << "'." << std::endl;
        // }, data.value);
        // std::cerr << "[line " << stmt->line << "]" << std::endl;
        // runtime_error = true;
    }

    print_result(data); // Print the data
    return data;
}

EvaluateData Interpreter::visitVarDecl(VarDecl* stmt){
    EvaluateData data;
    std::string var_name = stmt->name;
    if (stmt->initializer != NULL){
        data = evaluate(stmt->initializer);
    } else {
        data.type = STRING;
        data.value = "nil";
        data.line = stmt->line;
    }
    env->define(var_name, data);
    return data;
}

EvaluateData Interpreter::visitAssignVar(AssignVar* stmt){
    EvaluateData value = evaluate(stmt->value);

    auto it = locals.find(stmt->value.get());
    if (it != locals.end()){
        env->assign_at(it->second, stmt->name, value);
    } else {
        global->assign(stmt->name, value);
    }
    return value;
}

EvaluateData Interpreter::evaluateStmt(std::unique_ptr<Stmt>& node){
    return node->accept(*this);
}

void Interpreter::evaluate_block(std::vector<std::unique_ptr<Stmt>> &stmt, std::shared_ptr<Environment> &environ){
    std::shared_ptr previous = env;
    EvaluateData data;
    env = environ;

    for (int i=0; i<stmt.size(); i++){
        data = evaluateStmt(stmt[i]);
    }
    env = previous;
}

EvaluateData Interpreter::visitBlock(BlockNode* stmt){
    auto new_env = std::make_shared<Environment>(env);
    evaluate_block(stmt->block, new_env);
    return nil_data();
}

EvaluateData Interpreter::visitIfStmt(IfNode* stmt){
    EvaluateData condition = evaluate(stmt->condition);
    if (is_truthy(condition)){
        if (stmt->branch != nullptr){
            EvaluateData branch = evaluateStmt(stmt->branch);
        }
    } else if (stmt->else_branch != nullptr){
        EvaluateData elseBranch = evaluateStmt(stmt->else_branch);
    }
    return nil_data();
}

EvaluateData Interpreter::visitLogical(Logical* stmt){
    if (stmt->op == OR) {
        if (stmt->left != NULL){
            EvaluateData left = evaluate(stmt->left);
            if (is_truthy(left)) {
                return left;
            }
        }
        
        if (stmt->right != NULL){
            EvaluateData right = evaluate(stmt->right);
            return right;
        }
    } else if (stmt->op == AND){
        if (stmt->left != NULL){
            EvaluateData left = evaluate(stmt->left);
            if (!is_truthy(left)) {
                return left;
            }
        }
        if (stmt->right != NULL){
            return evaluate(stmt->right);
        }
    }
    return nil_data();
}

EvaluateData Interpreter::visitWhileStmt(WhileStmt* stmt){
    EvaluateData result = nil_data();
    while (is_truthy(evaluate(stmt->condition))) {
        if (stmt->body != nullptr) {
            result = evaluateStmt(stmt->body);
        }
    }
    return result;
}

EvaluateData Interpreter::visitForStmt(ForStmt* stmt){
    // Create a new environment for the for loop control scope
    auto new_env = std::make_shared<Environment>(env);
    std::shared_ptr<Environment> previous = env;
    env = new_env;
    
    // Initialize
    if (stmt->initializer != nullptr){
        evaluateStmt(stmt->initializer);
    }
    
    EvaluateData result = nil_data();
    while (true) {
        // Check condition
        if (stmt->condition != nullptr) {
            EvaluateData cond = evaluate(stmt->condition);
            if (!is_truthy(cond)) {
                break;
            }
        }

        // Execute body (body will create its own scope if it's a block)
        if (stmt->body != nullptr){
            result = evaluateStmt(stmt->body);
        }

        // Execute increment
        if (stmt->increment != nullptr) {
            evaluate(stmt->increment);
        }
    }
    
    // Restore previous environment
    env = previous;
    return result;
}

EvaluateData clock_function(std::vector<EvaluateData> args){
    using namespace std::chrono;
    auto now = system_clock::now();
    auto duration = now.time_since_epoch();
    auto seconds = duration_cast<std::chrono::seconds>(duration).count();

    EvaluateData data;
    data.value = static_cast<double>(seconds);
    data.type = NUMBER;
    return data;
}

void Interpreter::init_native_functions(){
    auto clock_fn = std::make_unique<NativeFunction>("clock", 0, clock_function);
    EvaluateData func_data;
    func_data.type = FUN;
    func_data.function_value = std::move(clock_fn);
    std::string name = "clock";

    env->define(name, func_data);
}

EvaluateData Interpreter::visitFunctionCall(FunctionCall* stmt){
    EvaluateData callee = evaluate(stmt->callee);

    switch (callee.type){
        case FUN: {
            std::vector<EvaluateData> arg;
            for (int i=0; i<stmt->arguments.size(); i++){ // Handle with setting function parameters
                arg.emplace_back(evaluate(stmt->arguments[i]));
            }

            std::shared_ptr<Callable> func = callee.function_value;
            if (arg.size() != func->arity()){
                runtime_error = true;
                return nil_data();
            }
            return func->call(arg);
        }
        case CLASS: {
            if (callee.instance != nullptr) {
                print_function_runtime_error(stmt->callee->line);
                return nil_data();
            }

            std::vector<EvaluateData> arg;
            for (int i=0; i<stmt->arguments.size(); i++){
                arg.emplace_back(evaluate(stmt->arguments[i]));
            }
            
            // Create new instance of the class
            auto instance = std::make_shared<ClassInstance>(callee.class_value);
            EvaluateData data;
            data.line = callee.line;
            data.type = CLASS;
            data.instance = instance;

            // Check if we call init
            EvaluateData init_method = instance->get("init");
             if (init_method.type == FUN) {
                if (arg.size() != init_method.function_value->arity()) {
                    runtime_error = true;
                    return nil_data();
                }
                init_method.function_value->call(arg);
            } else if (arg.size() > 0) {
                runtime_error = true;
                return nil_data();
            }
            
            return data;
        }
        default:
            print_function_runtime_error(callee.line);
            return nil_data();
    }
}

EvaluateData Interpreter::visitFunction(Function* stmt){
    std::vector<std::string> params;
    for (int i=0; i<stmt->arguments.size(); i++){
        params.push_back(stmt->arguments[i]);
    }

    auto function = std::make_shared<UserFunction>(
        stmt->name, // function name
        stmt, // function body
        params, // parameter names
        env, // Environment
        this, // evaluator instance
        false
    );

    EvaluateData data;
    data.type = FUN;
    data.function_value = function;
    data.line = stmt->line;

    env->define(stmt->name, data);

    return data;
}

EvaluateData Interpreter::visitFunctionReturn(FunctionReturn* stmt){
    EvaluateData data = nil_data();
    
    if (stmt->value != nullptr){
        data = evaluate(stmt->value);
    } else {
        data.type = STRING;
        data.value = "nil"; // If we return without any data, then return nil
    }
    
    throw ReturnException(data);
}

EvaluateData Interpreter::visitVariableExpr(Variable* expr){
    EvaluateData var = lookup_var(expr->name, expr);

    if (var.type == NIL) {
        EvaluateData error_data;
        error_data.type = NIL;
        error_data.value = expr->name;
        error_data.line = expr->line;
        runtime_error = true;
        return error_data;
    }
    return var;
}

EvaluateData Interpreter::visitClassStmt(ClassStmt* stmt){
    EvaluateData superclass = nil_data();
    std::shared_ptr<Class> superclass_ptr = nullptr;

    if (stmt->superclass != nullptr){
        superclass = evaluate(stmt->superclass);

        if (superclass.type != CLASS){
            std::cerr << "Superclass must be a class." << std::endl;
            std::cerr << "[line " << stmt->superclass->line << "]" << std::endl;
            runtime_error = true;
            return nil_data();
        }
        superclass_ptr = superclass.class_value;
    }

    EvaluateData placeholder;
    placeholder.line = stmt->line;
    placeholder.type = NIL;
    env->define(stmt->name, placeholder);

    //// Store previous before creating one for super
    std::shared_ptr<Environment> previous = env;
    if (stmt->superclass != nullptr){
        env = std::make_shared<Environment>(env);
        env->define("super", superclass);
    }

    std::unordered_map<std::string, std::shared_ptr<UserFunction>> methods;
    for (auto &fn : stmt->methods) {
        auto function = std::make_shared<UserFunction>(
            fn->name,
            fn.get(),
            fn->arguments,
            env,
            this,
            (fn->name == "init")? true : false
        );
        methods[fn->name] = function;
    }

    auto class_ = std::make_shared<Class>(stmt->name, methods, std::move(superclass_ptr));
    EvaluateData classData;
    classData.line = stmt->line;
    classData.type = CLASS; // Set string so user can print class name
    classData.class_value = class_;
    classData.value = stmt->name;

    if (stmt->superclass != nullptr){
        env = previous;
    }

    env->assign(stmt->name, classData);
    return classData;
}

EvaluateData Interpreter::visitGetExpr(GetExpr* expr){
    EvaluateData data = evaluate(expr->object);
    
    if (data.instance != nullptr){
        EvaluateData temp = data.instance->get(expr->name);
        if (temp.type == NIL){
            if (!runtime_error){
                std::cerr << "Undefined property '" << expr->name << "'." << std::endl;
                std::cerr << "[line " << expr->line << "]" << std::endl;
                runtime_error = true;
            }
            return nil_data();
        }
        return temp;
    }
    
    if (!runtime_error) {
        std::cerr << "Only instances have properties." << std::endl;
        std::cerr << "[line " << expr->line << "]" << std::endl;
        runtime_error = true;
    }

    return nil_data();
}

EvaluateData Interpreter::visitSetExpr(SetExpr* expr){
    EvaluateData data = evaluate(expr->object);

    if (data.instance == nullptr){
        std::cerr << "Only instances have fields." << std::endl;
        std::cerr << "[line " << expr->line << "]" << std::endl;
        runtime_error = true;
        return nil_data();
    }
    EvaluateData value = evaluate(expr->value);
    data.instance->set(expr->name, value);
    return value;
}

EvaluateData Interpreter::visitThisExpr(ThisExpr* expr){
    EvaluateData result = lookup_var(expr->keyword, expr);
    return result;
}

EvaluateData Interpreter::visitSuperExpr(SuperExpr* expr){
    auto it = locals.find(expr);
    if (it != locals.end()){
        int distance = it->second;
        EvaluateData superclassData = env->get_at(it->second, "super");
        auto superclass = superclassData.class_value;

        EvaluateData objectData = env->get_at(it->second-1, "this");
        auto object = objectData.instance;

        auto method = superclass->get_methods(expr->method);
        if (method != nullptr){
            auto func = method->bind(object);
            return func;
        } else {
            std::cerr << "Undefined property '" << expr->method << "'." << std::endl;
            std::cerr << "[line " << expr->line << "]" << std::endl;
            runtime_error = true;
        }
    }
    return nil_data();
}

int Interpreter::handle_statements(std::vector<std::unique_ptr<Stmt>> &node){
    Resolver resolver(this);
    resolver.resolve_stmt(node);

    if (resolver.syntax_error){
        return -1;
    }
    
    init_native_functions();
    for (auto &stmt : node){
        if (runtime_error){
            break;
        }
        EvaluateData data = stmt->accept(*this);
    }
    return runtime_error;
}