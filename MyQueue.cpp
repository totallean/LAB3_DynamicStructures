#include "MyQueue.h"
#include <iostream>

MyQueue::MyQueue() : head(nullptr), tail(nullptr)
{
}

MyQueue::~MyQueue()
{
    while (!isEmpty())
    {
        Dequeue();
    }
}

void MyQueue::Enqueue(const std::string& elem)
{
    Node* newNode = new Node(elem);
    if (isEmpty()) {
        head = tail = newNode;
    }
    else
    {
        tail->next = newNode;
        tail = newNode;
    }
}

std::string MyQueue::Dequeue()
{
    if (isEmpty())
    {
        std::cout << "Queue is empty. Cannot dequeue." << std::endl;
        return "";
    }
    Node* nodeToDelete = head;
    std::string value = head->data;
    head = head->next;
    if (head == nullptr)
    {
        tail = nullptr;
    }
    delete nodeToDelete;
    return value;
}

std::string MyQueue::Front()
{
    if (isEmpty())
    {
        std::cout << "Queue is empty. No front element." << std::endl;
        return "";
    }
    return head->data;
}

bool MyQueue::isEmpty() const
{
    return head == nullptr;
}

void MyQueue::Print() const
{
    Node* current = head;
    std::cout << "Queue (head to tail): ";
    while (current != nullptr)
    {
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}
