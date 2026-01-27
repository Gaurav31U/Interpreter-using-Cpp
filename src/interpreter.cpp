#include "interpreter.h"

#include "expressions/assign.h"
#include "expressions/binary.h"
#include "expressions/call.h"
#include "expressions/get.h"
#include "expressions/grouping.h"
#include "expressions/literal.h"
#include "expressions/logical.h"
#include "expressions/set.h"
#include "expressions/super.h"
#include "expressions/this.h"
#include "expressions/unary.h"
#include "expressions/variable.h"
#include "expressions/block_stmt.h"
#include "expressions/class_stmt.h"
#include "expressions/expr_stmt.h"
#include "expressions/if_stmt.h"
#include "expressions/print_stmt.h"
#include "expressions/return_stmt.h"
#include "expressions/var_stmt.h"
#include "expressions/while_stmt.h"
#include "utils.h"
#include <iostream>
#include "exception.h"
#include "astprinter.h"
#include "lox_function.h"
#include "lox_class.h"
#include "lox_instance.h"

namespace clox {

interpreter_t::interpreter_t ()
{
    m_globals = std::make_shared<Environment>();
    m_environment = m_globals;
    m_clock_fct = std::make_shared<clock_fct>();
    m_globals->define ("clock", m_clock_fct);
    m_dump_fct = std::make_shared<dump_fct>();
    m_globals->define ("dump", m_dump_fct);

}

std::string interpreter_t::interpret (statement_list_t program)
{
    try {
        for (const auto& s: program) {
            execute (s);
        }
    }
    catch (clox::RuntimeError& e) {
        throw (e);
    }
    return "";
}

env_var_t_ptr interpreter_t::evaluate (expr_t_ptr expr) {
    expr->accept (this);
    return m_interpreted_value;
}

void interpreter_t::resolve (expr_t* expr, size_t depth) {
    // std::cout << "DBG Resolving [" << expr << "] (" << static_cast<int>(expr->m_expr_type) << ") in local scope with depth " << depth << std::endl;
    m_locals.insert ({expr, depth});
}

void interpreter_t::visitBaseExpr (expr_t& expr) {
}

void interpreter_t::visitAssignExpr (assign_t& expr) {
    auto value = evaluate(expr.m_value);
    auto locals_expr = m_locals.find (&expr);
    if (locals_expr != m_locals.end()) {
        size_t distance = locals_expr->second;
        m_environment->assignAt (distance, expr.m_name, value);
    } else {
        m_environment->assign (expr.m_name, value);
    }

    m_interpreted_value = value;
}

void interpreter_t::visitBinaryExpr (binary_t& expr) {
    env_var_t_ptr left = evaluate (expr.m_left);
    env_var_t_ptr right = evaluate (expr.m_right);
    // std::cout << "Interpret Binary expression of type " << static_cast<int>(expr.m_expr_type) << "." << std::endl;
    switch (expr.m_operator.m_type) {
        case token_type_e::STAR:
            checkNumberOperands(expr.m_operator, left->type, right->type);
            m_interpreted_value = std::make_shared<env_var_t>(stuff_double_in_string(atof(left->value.c_str()) * atof(right->value.c_str())), expr_t_e::IS_NUM);
            return;
        case token_type_e::SLASH:
            checkNumberOperands(expr.m_operator, left->type, right->type);
            m_interpreted_value = std::make_shared<env_var_t>(stuff_double_in_string(atof(left->value.c_str()) / atof(right->value.c_str())), expr_t_e::IS_NUM);
            return;
        case token_type_e::PLUS:
            if ((left->type == expr_t_e::IS_STRING) && (right->type == expr_t_e::IS_STRING)) {
                m_interpreted_value = std::make_shared<env_var_t>(left->value + right->value, expr_t_e::IS_STRING);
            }
            else if ((left->type == expr_t_e::IS_NUM) && (right->type == expr_t_e::IS_NUM)) {
                m_interpreted_value = std::make_shared<env_var_t>(stuff_double_in_string(atof(left->value.c_str()) + atof(right->value.c_str())), expr_t_e::IS_NUM);
            }
            else {
                std::cerr << "Operands must be two numbers or two strings [" << static_cast<int>(left->type) << "]-[" << static_cast<int>(right->type) << "]." << std::endl;
                throw (RuntimeError (expr.m_operator, "Operands must be two numbers or two strings."));
            }
            return;
        case token_type_e::MINUS:
            checkNumberOperands(expr.m_operator, left->type, right->type);
            m_interpreted_value = std::make_shared<env_var_t>(stuff_double_in_string(atof(left->value.c_str()) - atof(right->value.c_str())), expr_t_e::IS_NUM);
            return;
        case token_type_e::GREATER:
            checkNumberOperands(expr.m_operator, left->type, right->type);
            m_interpreted_value = std::make_shared<env_var_t>((std::atof(left->value.c_str()) > std::atof(right->value.c_str())) ? "true" : "false", expr_t_e::IS_BOOL);
            return;
        case token_type_e::GREATER_EQUAL:
            checkNumberOperands(expr.m_operator, left->type, right->type);
            m_interpreted_value = std::make_shared<env_var_t>((std::atof(left->value.c_str()) >= std::atof(right->value.c_str())) ? "true" : "false", expr_t_e::IS_BOOL);
            return;
        case token_type_e::LESS:
            checkNumberOperands(expr.m_operator, left->type, right->type);
            m_interpreted_value = std::make_shared<env_var_t>((std::atof(left->value.c_str()) < std::atof(right->value.c_str())) ? "true" : "false", expr_t_e::IS_BOOL);
            return;
        case token_type_e::LESS_EQUAL:
            checkNumberOperands(expr.m_operator, left->type, right->type);
            m_interpreted_value = std::make_shared<env_var_t>((std::atof(left->value.c_str()) <= std::atof(right->value.c_str())) ? "true" : "false", expr_t_e::IS_BOOL);
            return;
        case token_type_e::EQUAL_EQUAL:
            if (left->type != right->type) {
                m_interpreted_value = std::make_shared<env_var_t>("false", expr_t_e::IS_BOOL);
                return;
            }
            m_interpreted_value = std::make_shared<env_var_t>((left->value == right->value) ? "true" : "false", expr_t_e::IS_BOOL);
            return;
        case token_type_e::BANG_EQUAL:
            m_interpreted_value = std::make_shared<env_var_t>((left->value != right->value) ? "true" : "false", expr_t_e::IS_BOOL);
            return;
    }
    m_interpreted_value = std::make_shared<env_var_t>("", expr_t_e::IS_NIL);
}

void interpreter_t::visitCallExpr (call_t& expr) {
    env_var_t_ptr callee = evaluate (expr.m_callee);
    // std::cout << "Interpreter: visit call " << static_cast<int>(expr.m_callee->m_expr_type) << " - " << static_cast<int>(callee->type) << std::endl;

    std::vector<env_var_t_ptr> arguments;
    for (auto e: expr.m_arguments) {
        arguments.emplace_back (evaluate (e));
    }

    // LoxCallable function = (LoxCallable)callee;
    if ((callee->type != expr_t_e::IS_CALLABLE) && (callee->type != expr_t_e::IS_CLASS)) {
        // std::cout << "cant call non-functions and non-classes " << static_cast<int>(callee->type) << std::endl;
        std::string klassname = "klass_" + callee->value;
        auto callee2 = m_environment->get (token_t{token_type_e::CLASS_TOKEN, klassname, klassname, 0});
        if ((callee2->type != expr_t_e::IS_CALLABLE) && (callee2->type != expr_t_e::IS_CLASS)) {
            throw RuntimeError(expr.m_paren, "Can only call functions and classes, but is " + std::to_string(static_cast<int>(callee->type)) + " - " + callee->value);
        }
        else {
            callee = callee2;
        }
        
    }
    LoxCallable* callee_cast = dynamic_cast<LoxCallable*>(&*callee);
    if (arguments.size() != callee_cast->arity()) {
        throw RuntimeError (expr.m_paren, "Expected " +
            std::to_string(callee_cast->arity()) + " arguments but got " +
            std::to_string(arguments.size()) + ".");
    }
    // std::cout << "Interpreter: going to call " << callee_cast->value << std::endl;
    m_interpreted_value = callee_cast->call (this, arguments);
}

void interpreter_t::visitGetExpr (get_t& expr) {
    auto object = evaluate (expr.m_object);
    if (typeid(*object) == typeid(lox_instance)) {
        // std::cout << " Get expr: [" << object->value << "] is of type lox_instance" << std::endl;
        auto inst = dynamic_cast<lox_instance&>(*object);
        m_interpreted_value = inst.get (expr.m_name);
    }
    else {
        // std::cout << " Get expr: [" << object->value << "] is NOT of type lox_instance" << std::endl;
        throw RuntimeError(expr.m_name, "Only instances have properties.");
    }
}

void interpreter_t::visitGroupingExpr (grouping_t& expr) {
    m_interpreted_value = evaluate (expr.m_expression);
}

void interpreter_t::visitLiteralExpr (literal_t& expr) {
    if (expr.m_value.size() > 2) {
        if (expr.m_value.substr(expr.m_value.size()-2) == ".0") {
            m_interpreted_value = std::make_shared<env_var_t>(expr.m_value.substr(0, expr.m_value.size()-2), expr_t_e::IS_NUM);
            return;
        }
    }
    m_interpreted_value = std::make_shared<env_var_t>(expr.m_value, expr.m_expr_type);
}

void interpreter_t::visitLogicalExpr (logical_t& expr) {
    auto left = evaluate(expr.m_left);

    if (expr.m_operator.m_type == token_type_e::OR_TOKEN) {
      if (isTruthy(left)) {
        m_interpreted_value = left;
        return;
      }
    } else {
      if (!isTruthy(left)) {
        m_interpreted_value = left;
        return;
      }
    }
    m_interpreted_value = evaluate(expr.m_right);
}

void interpreter_t::visitSetExpr (set_t& expr) {
    // std::cout << "Interpreter going to set " << expr.m_name.m_lexeme << " on instance" << std::endl;
    auto object = evaluate (expr.m_object);
    // std::cout << "instance [" << &(*object) << "]" << std::endl;
    if (typeid(*object) != typeid(lox_instance)) {
        throw RuntimeError (expr.m_name, "Only instances have fields.");
    }
    auto value = evaluate (expr.m_value);
    auto inst = dynamic_cast<lox_instance*>(&*object);
    // std::cout << "Interpreter setting " << expr.m_name.m_lexeme << " on instance [" << &inst << "]" << std::endl;
    // inst->print_fields();
    inst->set (expr.m_name, value);
    m_interpreted_value = value;
}

void interpreter_t::visitSuperExpr (super_t& expr) {
    // std::cout << "Interpreter visit super." << std::endl;
    // expr.accept (&m_ast_printer);
    auto locals_expr = m_locals.find (&expr);
    if (locals_expr != m_locals.end()) {
        size_t distance = locals_expr->second;
        auto env_sup = m_environment->getAt (distance, token_t {token_type_e::SUPER_TOKEN, "super", "super", 0});
        // std::cout << "env_sup " << env_sup->value << std::endl;
        auto superclass = dynamic_cast<lox_class*>(&*env_sup);
        auto obj_this = m_environment->getAt (distance-1, token_t {token_type_e::THIS_TOKEN, "this", "this", 0});
        // std::cout << "obj_this " << obj_this->value << std::endl;
        auto obj = dynamic_cast<lox_instance*>(&*obj_this);

        auto method = superclass->findMethod (expr.m_method.m_lexeme);
        if (method == nullptr) {
            throw RuntimeError (expr.m_method, "Undefined property '" + expr.m_method.m_lexeme + "'.");
        }
        m_interpreted_value = method->bind(std::make_shared<lox_instance>(*obj));
    }
}

void interpreter_t::visitThisExpr (this_t& expr) {
    m_interpreted_value = lookupVariable (expr.m_keyword, &expr);
    m_interpreted_value->type = expr_t_e::IS_THIS;
}

void interpreter_t::visitUnaryExpr (unary_t& expr) {
    env_var_t_ptr right = evaluate (expr.m_right);
    switch (expr.m_operator.m_type) {
    case token_type_e::BANG:
        if (!isTruthy (right)) {
            m_interpreted_value = std::make_shared<env_var_t>("true", expr_t_e::IS_BOOL);
            return;
        }
        m_interpreted_value = std::make_shared<env_var_t>("false", expr_t_e::IS_BOOL);
        return;
    case token_type_e::MINUS:
        checkNumberOperand (expr.m_operator, expr.m_right->m_expr_type);
        m_interpreted_value = std::make_shared<env_var_t>(stuff_double_in_string(-std::atof(right->value.c_str())), expr_t_e::IS_NUM);
        return;
    }
    m_interpreted_value = std::make_shared<env_var_t>("", expr_t_e::IS_NIL);
}
void interpreter_t::visitVariableExpr (variable_t& expr) {
    auto varval = lookupVariable (expr.m_name, &expr);
    m_interpreted_value = varval;
}

void interpreter_t::visitBlockStmt (block_stmt_t& stmt) {
    // DEBUG OUTPUT
    if (CLOX_DEBUG_OUTPUT) {
        std::cout << "Block Statement {" << std::endl;
        std::cout << std::endl << "}" << std::endl;    
    }
    executeBlock (stmt.m_statements, std::make_shared<Environment> (m_environment));
}
void interpreter_t::visitClassStmt (class_stmt_t& stmt) {
    // DEBUG OUTPUT
    if (CLOX_DEBUG_OUTPUT) {
        std::cout << "Class Statement {" << std::endl;
        std::cout << std::endl << "}" << std::endl;
    }
    env_var_t_ptr superclass = nullptr;
    if (stmt.m_superclass != nullptr) {
        superclass = evaluate (stmt.m_superclass);
        if (typeid(*superclass) != typeid(lox_class)) {
            throw RuntimeError (stmt.m_superclass->m_name, "Superclass must be a class.");
        }
    }
    m_environment->define (stmt.m_name.m_lexeme, nullptr);

    if (stmt.m_superclass != nullptr) {
        m_environment = std::make_shared<Environment> (m_environment);
        m_environment->define ("super", superclass);
    }

    std::map<std::string, std::shared_ptr<lox_function>> methods;
    for (auto method: stmt.m_methods) {
        std::shared_ptr<lox_function> f = std::make_shared<lox_function>(method, m_environment, method->m_name.m_lexeme == "init");
        methods.insert ({method->m_name.m_lexeme, f});
    }

    std::shared_ptr<lox_class> klass = std::make_shared<lox_class>(stmt.m_name.m_lexeme, dynamic_cast<lox_class*>(&*superclass), methods);

    if (stmt.m_superclass != nullptr) {
        m_environment = m_environment->m_enclosing;
    }
    m_environment->assign (stmt.m_name, klass);
    // Hack to make sure we can have instance names equal class names
    token_t shadow_token = stmt.m_name;
    shadow_token.m_lexeme = "klass_"+stmt.m_name.m_lexeme;
    m_environment->define (shadow_token.m_lexeme, klass);
    m_environment->assign (shadow_token, klass);
}


void interpreter_t::visitExpressionStmt (expr_stmt_t& stmt) {
    // DEBUG OUTPUT
    if (CLOX_DEBUG_OUTPUT) {
        std::cout << "Expression Statement {" << std::endl;
        clox::AstPrinter astp;
        astp.print_ast (stmt.m_expr);
        std::cout << std::endl << "}" << std::endl;
    }

    evaluate (stmt.m_expr);
    return;
}
void interpreter_t::visitFunctionStmt (function_stmt_t& stmt) {
    // DEBUG OUTPUT
    if (CLOX_DEBUG_OUTPUT) {
        std::cout << "Function Statement {" << std::endl;
        std::cout << std::endl << "}" << std::endl;
    }

    std::shared_ptr<lox_function> function = std::make_shared<lox_function>(std::make_shared<function_stmt_t>(stmt), m_environment, false);
    m_environment->define (stmt.m_name.m_lexeme, function);
}
void interpreter_t::visitIfStmt (if_stmt_t& stmt) {
    // DEBUG OUTPUT
    if (CLOX_DEBUG_OUTPUT) {
        std::cout << "If Statement {" << std::endl;
        std::cout << std::endl << "}" << std::endl;
    }

    if (isTruthy (evaluate (stmt.m_condition))) {
        execute (stmt.m_then_branch);
    } else if (stmt.m_else_branch != nullptr) {
        execute (stmt.m_else_branch);
    }
}

void interpreter_t::visitPrintStmt (print_stmt_t& stmt) {
    // DEBUG OUTPUT
    if (CLOX_DEBUG_OUTPUT) {
        std::cout << "Print Statement {" << std::endl;
        clox::AstPrinter astp;
        astp.print_ast (stmt.m_expr);
        std::cout << std::endl << "}" << std::endl;
    }

    auto value = evaluate (stmt.m_expr);
    // void interpreter_t::visitVariableExpr (variable_t& expr) {
    //     auto varval = m_environment->get (expr.m_name);
    //     auto varval = m_environment->get (expr.m_name);
    // auto varval = m_environment->get (expr.m_name);
    if (value->type == expr_t_e::IS_CALLABLE) {
        lox_function* fun = dynamic_cast<lox_function*>(&*value);
        std::cout << "<fn " << fun->m_declaration->m_name.m_lexeme << ">";
    } else {
        std::cout << value->value << std::endl;
    }
}

void interpreter_t::visitReturnStmt (return_stmt_t& stmt) {
    // DEBUG OUTPUT
    if (CLOX_DEBUG_OUTPUT) {
        std::cout << "Return Statement {" << std::endl;
        std::cout << std::endl << "}" << std::endl;
    }
    env_var_t_ptr value = std::make_shared<env_var_t>();
    if (stmt.m_value != nullptr) {
        value = evaluate (stmt.m_value);
    }
    throw ReturnExc (value);
}
void interpreter_t::visitVarStmt (var_stmt_t& stmt) {
    // DEBUG OUTPUT
    if (CLOX_DEBUG_OUTPUT) {
        std::cout << "Var Statement. Init " << stmt.m_name.m_lexeme << " to {" << std::endl;
        clox::AstPrinter astp;
        astp.print_ast (stmt.m_initializer);
        std::cout << std::endl << "}" << std::endl;
    }

    env_var_t_ptr value = std::make_shared<env_var_t>();
    if (stmt.m_initializer != nullptr) {
      value = evaluate (stmt.m_initializer);
    }

    m_environment->define (stmt.m_name.m_lexeme, value);
}

void interpreter_t::visitWhileStmt (while_stmt_t& stmt) {
    // DEBUG OUTPUT
    if (CLOX_DEBUG_OUTPUT) {
        std::cout << "While Statement {" << std::endl;
        std::cout << std::endl << "}" << std::endl;
    }

    while (isTruthy (evaluate(stmt.m_condition))) {
        execute (stmt.m_body);
    }
}

void interpreter_t::execute (stmt_t_ptr stmt) {
    stmt->accept (this);
}

void interpreter_t::executeBlock (std::vector<stmt_t_ptr> statements, std::shared_ptr<Environment> env) {
    std::shared_ptr<Environment> previous = m_environment;
    try {
        m_environment = env;

        // std::cout << "Execute block in environment nestlevel " << m_environment->m_nestlevel << std::endl;
        for (auto s : statements) {
            execute(s);
        }
    } catch ( ... ) {
        m_environment = previous;
        throw;
    }
    m_environment = previous;
}

bool interpreter_t::isTruthy (const env_var_t_ptr& expr) {
    if (expr->type == expr_t_e::IS_NIL) return false;
    if (expr->type == expr_t_e::IS_BOOL) return (expr->value == "true");
    return true;
}

void interpreter_t::checkNumberOperand (const token_t& op, expr_t_e e1) {
    if (e1 != expr_t_e::IS_NUM) {
        throw RuntimeError (op, "Operand must be a number.");
    }
}

void interpreter_t::checkNumberOperands (const token_t& op, expr_t_e e1, expr_t_e e2) {
    if ((e1 != expr_t_e::IS_NUM) || (e2 != expr_t_e::IS_NUM)) {
        throw RuntimeError (op, "Operands must be numbers.");
    }
}

env_var_t_ptr interpreter_t::lookupVariable (token_t name, expr_t* expr) {
    // std::cout << "DBG Looking up [" << expr << "] (" << static_cast<int>(expr->m_expr_type) << ") in local scope." << std::endl;
    auto locals_expr = m_locals.find (expr);
    if (locals_expr != m_locals.end()) {
        size_t distance = locals_expr->second;
        // std::cout << "DBG lookup var [" << name.m_lexeme << "] at distance " << distance << "." << std::endl;
        return m_environment->getAt (distance, name);
    }
    // std::cout << "DBG fallback lookup var [" << name.m_lexeme << "]." << std::endl;
    return m_environment->get (name);
}

} // namespace clox
