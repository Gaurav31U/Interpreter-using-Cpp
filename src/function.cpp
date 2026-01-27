#include "function.hpp"
#include "interpreter.hpp"

#include <iostream>
#include <memory>
#include <utility>

int UserFunction::arity() {
    return parameters.size();
}

std::string UserFunction::name() {
    return fn_name;
}

EvaluateData UserFunction::call(std::vector<EvaluateData> args) {
    auto new_env = std::make_shared<Environment>(closure);

    for (int i=0; i<parameters.size(); i++){
        new_env->define(parameters[i], args[i]);
    }

    auto previous_env = evaluator->take_env();
    evaluator->set_env(new_env);

    try {
        if (stmt->body.empty()){
            std::cout << std::endl; // Print no new line for empty function calls
        }
        evaluator->evaluate_block(stmt->body, new_env);
        evaluator->set_env(previous_env);
        if (isInitializer){
            return closure->get_at(0, "this");
        }
    } catch (ReturnException& e) {
        evaluator->set_env(previous_env);
        if (isInitializer){
            return closure->get_at(0, "this");
        }
        return e.value; // Return function value
    }

    EvaluateData temp;
    temp.type = NIL;
    temp.line = 0;
    return temp;
}
