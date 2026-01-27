#include "native_functions.h"
#include "definitions.h"
#include <chrono>
#include "interpreter.h"
#include "astprinter.h"

namespace clox {

        env_var_t_ptr clock_fct::call (interpreter_t* interpreter, std::vector<env_var_t_ptr> arguments) {
            auto time = std::chrono::system_clock::now(); // get the current time
            auto since_epoch = time.time_since_epoch(); // get the duration since epoch
            // I don't know what system_clock returns
            // I think it's uint64_t nanoseconds since epoch
            // Either way this duration_cast will do the right thing
            auto secs = std::chrono::duration_cast<std::chrono::seconds>(since_epoch);
            long now = secs.count(); // just like java (new Date()).getTime();
            return std::make_shared<env_var_t> (std::to_string(now), expr_t_e::IS_NUM);
        }

        env_var_t_ptr dump_fct::call (interpreter_t* interpreter, std::vector<env_var_t_ptr> arguments) {
            interpreter->m_environment->dump();

            auto time = std::chrono::system_clock::now(); // get the current time
            auto since_epoch = time.time_since_epoch(); // get the duration since epoch
            // I don't know what system_clock returns
            // I think it's uint64_t nanoseconds since epoch
            // Either way this duration_cast will do the right thing
            auto secs = std::chrono::duration_cast<std::chrono::seconds>(since_epoch);
            long now = secs.count(); // just like java (new Date()).getTime();
            return std::make_shared<env_var_t> (std::to_string(now), expr_t_e::IS_NUM);
        }

} // namespace clox
