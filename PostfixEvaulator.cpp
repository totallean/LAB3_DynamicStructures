#include "PostfixEvaluator.h"
#include <iostream>
#include <sstream>
#include <cmath>
#include <stdexcept>

double evaluatePostfix(const std::vector<std::string>& tokens)
{
    MyStack operandStack;

    for (const std::string& token : tokens)
    {
        if (token == "+" || token == "-" || token == "*" || token == "/" || token == "^" ||
            token == "ln" || token == "cos" || token == "sin" || token == "sqrt")
        {

            if (token == "ln" || token == "cos" || token == "sin" || token == "sqrt")
            {
                if (operandStack.isEmpty())
                {
                    throw std::runtime_error("Error: Not enough operands for unary operation " + token);
                }
                double operand = std::stod(operandStack.Pop());
                double result = 0.0;
                if (token == "ln") result = std::log(operand);
                else if (token == "cos") result = std::cos(operand);
                else if (token == "sin") result = std::sin(operand);
                else if (token == "sqrt") result = std::sqrt(operand);
                operandStack.Push(std::to_string(result));
            }
            else
            {
                if (operandStack.isEmpty())
                {
                    throw std::runtime_error("Error: Not enough operands for operation " + token);
                }
                double op2 = std::stod(operandStack.Pop());
                if (operandStack.isEmpty())
                {
                    throw std::runtime_error("Error: Not enough operands for operation " + token);
                }
                double op1 = std::stod(operandStack.Pop());

                double result = 0.0;
                if (token == "+") result = op1 + op2;
                else if (token == "-") result = op1 - op2;
                else if (token == "*") result = op1 * op2;
                else if (token == "/")
                {
                    if (op2 == 0) throw std::runtime_error("Error: Division by zero");
                    result = op1 / op2;
                }
                else if (token == "^") result = std::pow(op1, op2);

                operandStack.Push(std::to_string(result));
            }
        }
        else
        {
            operandStack.Push(token);
        }
    }

    if (operandStack.isEmpty())
    {
        throw std::runtime_error("Error: No result found");
    }
    double finalResult = std::stod(operandStack.Pop());
    if (!operandStack.isEmpty())
    {
        throw std::runtime_error("Error: Too many operands");
    }
    return finalResult;
}
