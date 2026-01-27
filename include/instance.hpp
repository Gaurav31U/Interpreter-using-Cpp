#ifndef INSTANCE_HPP
#define INSTANCE_HPP

#include "class.hpp"
#include "structs.hpp"

#include <string>
#include <memory>
#include <iostream>
#include <stdexcept>

class ClassInstance : public std::enable_shared_from_this<ClassInstance> {
    private:
        std::shared_ptr<Class> klass;
        std::unordered_map<std::string, EvaluateData> fields;
    public:
        ClassInstance(std::shared_ptr<Class> object) : klass(std::move(object)){}
        
        std::string toString(){
            return klass->class_name + " instance";
        }

        EvaluateData get(std::string name){
            if (fields.find(name) != fields.end()){
                return fields[name];
            }

            auto methods = klass->get_methods(name);
            if (methods != nullptr){
                return methods->bind(shared_from_this());
            }

            EvaluateData nil_data;
            nil_data.type = NIL;
            nil_data.line = 0;
            return nil_data;
        }

        void set(std::string name, EvaluateData value){
            fields[name] = value;
        }
};

#endif