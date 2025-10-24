#include "MyStack.h"
#include <iostream>

MyStack::MyStack() : topNode(nullptr)
{
}

MyStack::~MyStack()
{
    while (!isEmpty())
    {
        Pop();
    }
}

void MyStack::Push(const std::string& elem)
{
    Node* newNode = new Node(elem);
    newNode->next = topNode;
    topNode = newNode;
}

std::string MyStack::Pop()
{
    if (isEmpty())
    {
        std::cout << "Stack is empty. Cannot pop." << std::endl;
        return "";
    }
    Node* nodeToDelete = topNode;
    std::string value = topNode->data;
    topNode = topNode->next;
    delete nodeToDelete;
    return value;
}

std::string MyStack::Top()
{
    if (isEmpty())
    {
        std::cout << "Stack is empty. No top element." << std::endl;
        return "";
    }
    return topNode->data;
}

bool MyStack::isEmpty() const
{
    return topNode == nullptr;
}

void MyStack::Print() const
{
    Node* current = topNode;
    std::cout << "Stack (top to bottom): ";
    while (current != nullptr)
    {
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}
