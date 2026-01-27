#ifndef FUNCTION_HPP
#define FUNCTION_HPP

#include "structs.hpp"
#include "parser/parser.hpp"
#include "nodes/visitor.hpp"
#include "environment.hpp"

#include <vector>
#include <string>
#include <memory>
#include <functional>
#include <stdexcept>

class Interpreter;
class Environment;

class Callable {
    public:
        virtual ~Callable() = default;
        virtual EvaluateData call(std::vector<EvaluateData> arguments) = 0;
        virtual int arity() = 0; // Number of arguments
        virtual std::string name() = 0; // Function name
};

class NativeFunction : public Callable {
    private:
        std::string fn_name;
        int args;
        std::function<EvaluateData(std::vector<EvaluateData>)> function;
    public:
        NativeFunction(std::string name, int arity, std::function<EvaluateData(std::vector<EvaluateData>)> func)
            : fn_name(name), args(arity), function(func) {}

        EvaluateData call(std::vector<EvaluateData> args) override {
            return function(args);
        }

        std::string name() override {
            return fn_name;
        }

        int arity() override {
            return args;
        }
};

class UserFunction : public Callable {
    private:
        std::string fn_name; // Function name
        Function* stmt; // Body of the function (BlockNode)
        std::vector<std::string> parameters; // Function parameter names
        std::shared_ptr<Environment> closure; // Environment to where function was created
        Interpreter *evaluator;
        bool isInitializer;
    public:
        UserFunction(const std::string& name, Function *body, std::vector<std::string> args,
                 std::shared_ptr<Environment> env, Interpreter *eval, bool init)
            : fn_name(name), stmt(body), parameters(args), closure(std::move(env)), evaluator(eval), isInitializer(init) {}

        int arity() override;
        std::string name() override;
        EvaluateData call(std::vector<EvaluateData> args) override;

        void set_closure(std::shared_ptr<Environment> env) {
            closure = std::move(env);
        }
        
        EvaluateData bind(std::shared_ptr<ClassInstance> instance){
            auto env = std::make_shared<Environment>(closure);
            EvaluateData data;
            data.type = CLASS;
            data.instance = instance;
            env->define("this", data);
            auto function = std::make_shared<UserFunction>(
                fn_name,
                stmt,
                parameters,
                env,
                evaluator,
                isInitializer
            );
            EvaluateData func;
            func.function_value = function;
            func.type = FUN;
            return func;
        }
};

class ReturnException : public std::runtime_error {
    public:
        EvaluateData value;

        ReturnException(EvaluateData return_value) 
            : std::runtime_error("return"), value(return_value) {}
};

#endif