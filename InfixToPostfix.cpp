#include "InfixToPostfix.h"
#include <sstream>
#include <cctype>
#include <stdexcept>

int getPrecedence(const std::string& op)
{
    if(op == "+" || op == "-") return 1;
    if(op == "*" || op == "/") return 2;
    if(op == "^") return 3;
    return 0;
}

bool isOperator(const std::string& token)
{
    return token == "+" || token == "-" || token == "*" || token == "/" || token == "^";
}

bool isFunction(const std::string& token)
{
    return token == "ln" || token == "cos" || token == "sin" || token == "sqrt";
}

std::vector<std::string> infixToPostfix(const std::string& infix)
{
    std::vector<std::string> output;
    MyStack operatorStack;
    std::istringstream iss(infix);
    std::string token;

    while (iss >> token) {

        if (std::isdigit(token[0]) || (token[0] == '-' && token.length() > 1 && std::isdigit(token[1])) || token[0] == '.')
        {
            output.push_back(token);
        }
        else if (isFunction(token))
        {
             output.push_back(token);
        }
        else if (isOperator(token))
        {
            while (!operatorStack.isEmpty() &&
                   operatorStack.Top() != "(" &&
                   getPrecedence(operatorStack.Top()) >= getPrecedence(token))
            {
                output.push_back(operatorStack.Pop());
            }
            operatorStack.Push(token);
        }
        else if (token == "(")
        {
            operatorStack.Push(token);
        }
        else if (token == ")")
        {
            while (!operatorStack.isEmpty() && operatorStack.Top() != "(")
            {
                output.push_back(operatorStack.Pop());
            }
            if (!operatorStack.isEmpty() && operatorStack.Top() == "(") {
                operatorStack.Pop();
            }
            else
            {
                throw std::runtime_error("Mismatched parentheses in expression");
            }
        }
        else
        {
            output.push_back(token);
        }
    }

    while (!operatorStack.isEmpty())
    {
        std::string op = operatorStack.Pop();
        if (op == "(" || op == ")")
        {
            throw std::runtime_error("Mismatched parentheses in expression");
        }
        output.push_back(op);
    }

    return output;
}
