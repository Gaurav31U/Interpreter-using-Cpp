#pragma once

#include <string>

class Lox {
public:
    // Delete copy constructor and assignment operator
    Lox(const Lox&) = delete;
    Lox& operator=(const Lox&) = delete;
    
    // Delete move constructor and assignment operator
    Lox(Lox&&) = delete;
    Lox& operator=(Lox&&) = delete;

    // Static method to get the singleton instance
    static Lox& getInstance() {
        static Lox instance;
        return instance;
    }

    void runTokens(const std::string& input);
    void runFileTokens(const std::string& source);
    void runPromptTokens();
    void runParse(const std::string& input);
    void runFileParse(const std::string& source);
    void runPromptParse();
    void runEval(const std::string& input);
    void runFileEval(const std::string& source);
    void runPromptEval();
    void run(const std::string& input);
    void runFile(const std::string& source);
    void runPrompt();
    void setError(bool hadError) { _hadError = hadError; }
    void setRuntimeError(bool hadError) { _hadRuntimeError = hadError; }

private:
    // Make constructor private
    Lox() = default;
    ~Lox() = default;
    bool _hadError = false;
    bool _hadRuntimeError = false;
};
