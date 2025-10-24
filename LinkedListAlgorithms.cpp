#include "LinkedListAlgorithms.h"
#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <utility>

Node* reverseList(Node* head)
{
    Node* prev = nullptr;
    Node* current = head;
    Node* next = nullptr;

    while (current != nullptr)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}

Node* moveLastToFirst(Node* head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    Node* current = head;
    Node* prev = nullptr;
    while (current->next != nullptr)
    {
        prev = current;
        current = current->next;
    }
    prev->next = nullptr;
    current->next = head;
    return current;
}

int countUniqueIntegers(Node* head)
{
    std::set<int> uniqueElements;
    Node* current = head;
    while (current != nullptr)
    {
        uniqueElements.insert(std::stoi(current->data));
        current = current->next;
    }
    return static_cast<int>(uniqueElements.size());
}

Node* removeDuplicates(Node* head)
{
    if (head == nullptr) return head;

    std::set<int> seen;
    Node* current = head;
    Node* prev = nullptr;

    while (current != nullptr)
    {
        int val = std::stoi(current->data);
        if (seen.find(val) != seen.end())
        {
            prev->next = current->next;
            Node* nodeToDelete = current;
            current = current->next;
            delete nodeToDelete;
        }
        else
        {
            seen.insert(val);
            prev = current;
            current = current->next;
        }
    }
    return head;
}

Node* insertSelfAfterX(Node* head, int x)
{
    if (head == nullptr) return head;

    Node* current = head;
    while (current != nullptr && std::stoi(current->data) != x)
    {
        current = current->next;
    }

    if (current != nullptr)
    {
        Node* originalHead = head;
        Node* originalTail = head;
        while (originalTail->next != nullptr)
        {
            originalTail = originalTail->next;
        }

        Node* secondPartCopy = nullptr;
        Node* secondPartCopyTail = nullptr;
        Node* temp = current->next;
        while (temp != nullptr)
        {
            Node* newNode = new Node(temp->data);
            if (secondPartCopy == nullptr)
            {
                secondPartCopy = secondPartCopyTail = newNode;
            }
            else
            {
                secondPartCopyTail->next = newNode;
                secondPartCopyTail = newNode;
            }
            temp = temp->next;
        }

        current->next = secondPartCopy;
        if (secondPartCopy != nullptr)
        {
            secondPartCopyTail->next = originalHead;
        }
        else
        {
             if (current->next == nullptr)
             {
                 return head;
             }
             Node* fullCopy = nullptr;
             Node* fullCopyTail = nullptr;
             temp = originalHead;
             while (temp != nullptr)
             {
                 Node* newNode = new Node(temp->data);
                 if (fullCopy == nullptr)
                 {
                     fullCopy = fullCopyTail = newNode;
                 }
                 else
                 {
                     fullCopyTail->next = newNode;
                     fullCopyTail = newNode;
                 }
                 temp = temp->next;
             }
             current->next = fullCopy;
        }
    }
    return head;
}

Node* insertSorted(Node* head, int E)
{
    Node* newNode = new Node(std::to_string(E));

    if (head == nullptr || std::stoi(head->data) > E)
    {
        newNode->next = head;
        return newNode;
    }

    Node* current = head;
    while (current->next != nullptr && std::stoi(current->next->data) < E)
    {
        current = current->next;
    }
    newNode->next = current->next;
    current->next = newNode;
    return head;
}

Node* removeAllE(Node* head, int E)
{
    while (head != nullptr && std::stoi(head->data) == E)
    {
        Node* nodeToDelete = head;
        head = head->next;
        delete nodeToDelete;
    }

    if (head == nullptr) return head;

    Node* current = head;
    while (current->next != nullptr)
    {
        if (std::stoi(current->next->data) == E)
        {
            Node* nodeToDelete = current->next;
            current->next = nodeToDelete->next;
            delete nodeToDelete;
        }
        else
        {
            current = current->next;
        }
    }
    return head;
}

Node* insertBeforeE(Node* head, int F, int E)
{
    if (head == nullptr) return head;

    if (std::stoi(head->data) == E)
    {
        Node* newNode = new Node(std::to_string(F));
        newNode->next = head;
        return newNode;
    }

    Node* current = head;
    while (current->next != nullptr && std::stoi(current->next->data) != E)
    {
        current = current->next;
    }

    if (current->next != nullptr)
    {
        Node* newNode = new Node(std::to_string(F));
        newNode->next = current->next;
        current->next = newNode;
    }
    return head;
}

Node* appendList(Node* L_head, Node* E_head)
{
    if (L_head == nullptr) return E_head;
    if (E_head == nullptr) return L_head;

    Node* current = L_head;
    while (current->next != nullptr)
    {
        current = current->next;
    }
    current->next = E_head;
    return L_head;
}

std::pair<Node*, Node*> splitList(Node* head, int splitValue)
{
    Node* L1_head = nullptr;
    Node* L1_tail = nullptr;
    Node* L2_head = nullptr;
    Node* L2_tail = nullptr;

    Node* current = head;
    bool foundSplitValue = false;

    while (current != nullptr)
    {
        Node* newNode = new Node(current->data);
        if (!foundSplitValue)
        {
            if (std::stoi(current->data) == splitValue)
            {
                foundSplitValue = true;
                if (L2_head == nullptr)
                {
                    L2_head = L2_tail = newNode;
                }
                else
                {
                    L2_tail->next = newNode;
                    L2_tail = newNode;
                }
            }
            else
            {
                if (L1_head == nullptr)
                {
                    L1_head = L1_tail = newNode;
                }
                else
                {
                    L1_tail->next = newNode;
                    L1_tail = newNode;
                }
            }
        }
        else
        {
            if (L2_head == nullptr)
            {
                L2_head = L2_tail = newNode;
            }
            else
            {
                L2_tail->next = newNode;
                L2_tail = newNode;
            }
        }
        current = current->next;
    }

    if (!foundSplitValue)
    {
        L2_head = nullptr;
    }

    return std::make_pair(L1_head, L2_head);
}

Node* doubleList(Node* head) {
    if (head == nullptr) return head;

    Node* originalTail = head;
    while (originalTail->next != nullptr) {
        originalTail = originalTail->next;
    }

    Node* secondHalf = nullptr;
    Node* secondHalfTail = nullptr;
    Node* current = head;
    while (current != nullptr)
    {
        Node* newNode = new Node(current->data);
        if (secondHalf == nullptr)
        {
            secondHalf = secondHalfTail = newNode;
        }
        else
        {
            secondHalfTail->next = newNode;
            secondHalfTail = newNode;
        }
        current = current->next;
    }

    originalTail->next = secondHalf;
    return head;
}

Node* swapElements(Node* head, int val1, int val2) {
    if (val1 == val2 || head == nullptr) return head;

    Node* prev1 = nullptr;
    Node* curr1 = head;
    while (curr1 != nullptr && std::stoi(curr1->data) != val1)
    {
        prev1 = curr1;
        curr1 = curr1->next;
    }

    Node* prev2 = nullptr;
    Node* curr2 = head;
    while (curr2 != nullptr && std::stoi(curr2->data) != val2)
    {
        prev2 = curr2;
        curr2 = curr2->next;
    }

    if (curr1 == nullptr || curr2 == nullptr)
    {
        return head;
    }

    if (prev1 != nullptr)
    {
        prev1->next = curr2;
    }
    else
    {
        head = curr2;
    }

    if (prev2 != nullptr)
    {
        prev2->next = curr1;
    }
    else
    {
        head = curr1;
    }

    Node* temp = curr1->next;
    curr1->next = curr2->next;
    curr2->next = temp;

    return head;
}

void printList(Node* head)
{
    Node* current = head;
    while (current != nullptr)
    {
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}

Node* createListFromVector(const std::vector<int>& vec)
{
    if (vec.empty()) return nullptr;

    Node* head = new Node(std::to_string(vec[0]));
    Node* current = head;
    for (size_t i = 1; i < vec.size(); ++i)
    {
        current->next = new Node(std::to_string(vec[i]));
        current = current->next;
    }
    return head;
}

void deleteList(Node* head)
{
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}
