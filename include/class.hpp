#ifndef CLASS_HPP
#define CLASS_HPP

#include "function.hpp"
#include "structs.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

class ClassInstance;

class Class : public Callable, public std::enable_shared_from_this<Class> {
    private:
        std::unordered_map<std::string, std::shared_ptr<UserFunction>> methods;
        std::shared_ptr<Class> superclass;
    public:
        std::string class_name;
        Class(std::string name, std::unordered_map<std::string, std::shared_ptr<UserFunction>> methods, std::shared_ptr<Class> superclass)
            : class_name(name), methods(methods) {
                this->superclass = superclass;
            }

        EvaluateData call(std::vector<EvaluateData> args) override {
            auto new_instance = std::make_shared<ClassInstance>(shared_from_this());

            std::shared_ptr<UserFunction> initializer = get_methods("init");
            if (initializer != nullptr){
                EvaluateData init = initializer->bind(new_instance);
                init.function_value->call(args);
            }
            EvaluateData data;
            data.type = CLASS;
            data.instance = std::move(new_instance);
            return data;
        }

        std::string name() override {
            return class_name;
        }

        int arity(){
            std::shared_ptr<UserFunction> initializer = get_methods("init");
            if (initializer == nullptr){
                return 0;
            }
            return initializer->arity();
        }

        std::shared_ptr<UserFunction> get_methods(std::string name){
            if (methods.find(name) != methods.end()){
                return methods[name];
            }

            if (superclass != nullptr){
                return superclass->get_methods(name);
            }

            return nullptr;
        }
        
};

#endif