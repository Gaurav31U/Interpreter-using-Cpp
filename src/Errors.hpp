#pragma once

#include <string>
#include <iostream>

#include "Tokens.hpp"

namespace eval {

class RuntimeError;

} // namespace eval

namespace errors {

void report(int line, const std::string& where, const std::string& message);

void error(int line, const std::string& message);

void error(Token token, const std::string& message);

void runtimeError(const eval::RuntimeError& runtimeError);

} // namespace errors
