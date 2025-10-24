#ifndef MyQueue_h
#define MyQueue_h

#include "Node.h"
#include <iostream>
#include <string>

class MyQueue
{
private:
    Node* head;
    Node* tail;
public:
    MyQueue();

    ~MyQueue();

    void Enqueue(const std::string& elem);
    std::string Dequeue();
    std::string Front();
    bool isEmpty() const;
    void Print() const;
};

#endif /* MyQueue_h */
