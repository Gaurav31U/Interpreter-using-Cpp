#ifndef ENVIRONMENT_HPP
#define ENVIRONMENT_HPP

#include "nodes/stmt.hpp"
#include "structs.hpp"

#include <iostream>
#include <unordered_map>
#include <string>
#include <memory>

class Environment : public std::enable_shared_from_this<Environment> {
    private:
        std::unordered_map<std::string, EvaluateData> value;
    public:
        std::shared_ptr<Environment> enclosing;

        Environment() : enclosing(nullptr) {}

        Environment(std::shared_ptr<Environment> enclosing)
            : enclosing(std::move(enclosing)) {}

        void define(std::string name, EvaluateData& data){
            value[name] = data;
        }

        void assign(std::string& name, EvaluateData& data){
            auto it = value.find(name);
            if (it != value.end()) {
                it->second = data;
                return;
            } else if (enclosing != nullptr){
                return enclosing->assign(name, data);
            }
            return;
        }
        
        EvaluateData get(std::string name){
            auto it = value.find(name);
            if (it != value.end()){
                return it->second;
            } else if (enclosing != nullptr){
                return enclosing->get(name);
            }
            EvaluateData data;
            data.type = NIL;
            return data;
        }

        std::shared_ptr<Environment> ancestor(int distance){
            std::shared_ptr<Environment> environment = shared_from_this();
            for (int i=0; i<distance; i++){
                environment = environment->enclosing;
            }
            return environment;
        }

        EvaluateData get_at(int distance, std::string name){
            auto env = ancestor(distance);
            auto it = env->value.find(name);
            if (it != env->value.end()) {
                return it->second;
            }
            // Return nil if not found
            EvaluateData nil_data;
            nil_data.type = NIL;
            nil_data.line = 0;
            return nil_data;
        }

        void assign_at(int distance, std::string name, EvaluateData value){
            ancestor(distance)->value[name] = value;
        }
};

#endif