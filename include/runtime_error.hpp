#ifndef RUNTIME_ERROR_HPP
#define RUNTIME_ERROR_HPP

#include <string>
#include <stdexcept>

class RuntimeError : public std::runtime_error {
    private:
        std::string message;

    private:
        RuntimeError(std::string message) : std::runtime_error(message) {}
};

#endif
