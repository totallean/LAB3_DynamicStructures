#ifndef MyStack_h
#define MyStack_h

#include "Node.h"
#include <iostream>
#include <string>

class MyStack
{
private:
    Node* topNode;

public:
    MyStack();

    ~MyStack();

    void Push(const std::string& elem);
    std::string Pop();
    std::string Top();
    bool isEmpty() const;
    void Print() const;
};

#endif /* MyStack_h */
