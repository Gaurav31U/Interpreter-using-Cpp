#pragma once

#include <sstream>
#include <string>

#include "Expression.hpp"

struct PrintVisitor {
    std::string operator()(const syntax::BinaryExpression& expr) {
        std::stringstream ss;
        ss << "(" << expr.op.lexeme << " " << std::visit(*this, *expr.left) << " " << std::visit(*this, *expr.right) << ")";
        return ss.str();
    }
    std::string operator()(const syntax::GetExpression& expr) {
        std::stringstream ss;
        ss << "(get " << std::visit(*this, *expr.object) << " " << expr.name.toString() << ")";
        return ss.str();
    }
    std::string operator()(const syntax::UnaryExpression& expr) {
        std::stringstream ss;
        ss << "(" << expr.op.lexeme << " " << std::visit(*this, *expr.right) << ")";
        return ss.str();
    }
    std::string operator()(const syntax::LiteralExpression& expr) {
        std::stringstream ss;
        ss << literalToString(expr.lexeme, expr.value);
        return ss.str();
    }
    std::string operator()(const syntax::GroupingExpression& expr) {
        std::stringstream ss;
        ss << "(group " << std::visit(*this, *expr.expression) << ")";
        return ss.str();
    }

    std::string operator()(const syntax::VariableExpression& expr) {
        std::stringstream ss;
        ss << "(var " << expr.name.toString() << ")";
        return ss.str();
    }

    std::string operator()(const syntax::AssignExpression& expr) {
        std::stringstream ss;
        ss << "(assign " << expr.name.toString() << std::visit(*this, *expr.value) << ")";
        return ss.str();
    }

    std::string operator()(const syntax::LogicalExpression& expr) {
        std::stringstream ss;
        ss << "(logical " << std::visit(*this, *expr.left) << " " << expr.op.toString() << " " << std::visit(*this, *expr.right) << ")";
        return ss.str();
    }

    std::string operator()(const syntax::CallExpression& expr) {
        std::stringstream ss;
        ss << "(call " << std::visit(*this, *expr.callee) << "(args";
        for (const auto& arg : expr.arguments) {
            ss << " " << std::visit(*this, *arg) << ",";
        }
        ss << ") )";
        return ss.str();
    }
    std::string operator()(const syntax::SetExpression& expr) {
        std::stringstream ss;
        ss << "(set " << std::visit(*this, *expr.object) << " " << expr.name.toString() << " " << std::visit(*this, *expr.value) << ")";
        return ss.str();
    }
    std::string operator()(const syntax::SuperExpression& expr) {
        std::stringstream ss;
        ss << "(super " << expr.keyword.toString() << " " << expr.method.toString();
        return ss.str();
    }
    std::string operator()(const syntax::ThisExpression& expr) {
        std::stringstream ss;
        ss << "(this " << expr.keyword.toString() << ")";
        return ss.str();
    }
};
