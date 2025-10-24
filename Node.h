// Node.h
#ifndef Node_h
#define Node_h

#include <string>

struct Node
{
    std::string data;
    Node* next;

    Node(const std::string& value) : data(value), next(nullptr) {}
};

#endif /* Node_h */
