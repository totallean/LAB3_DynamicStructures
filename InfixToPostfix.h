#ifndef InfixToPostfix_h
#define InfixToPostfix_h

#include "MyStack.h"
#include <string>
#include <vector>

std::vector<std::string> infixToPostfix(const std::string& infix);

int getPrecedence(const std::string& op);

#endif /* InfixToPostfix_h */
