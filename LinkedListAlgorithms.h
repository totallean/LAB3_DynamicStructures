#ifndef LinkedListAlgorithms_h
#define LinkedListAlgorithms_h

#include "Node.h"
#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <algorithm>

Node* reverseList(Node* head);
Node* moveLastToFirst(Node* head);
int countUniqueIntegers(Node* head);
Node* removeDuplicates(Node* head);
Node* insertSelfAfterX(Node* head, int x);
Node* insertSorted(Node* head, int E);
Node* removeAllE(Node* head, int E);
Node* insertBeforeE(Node* head, int F, int E);
Node* appendList(Node* L_head, Node* E_head);
std::pair<Node*, Node*> splitList(Node* head, int splitValue);
Node* doubleList(Node* head);
Node* swapElements(Node* head, int val1, int val2);
void printList(Node* head);
Node* createListFromVector(const std::vector<int>& vec);
void deleteList(Node* head);

#endif /* LinkedListAlgorithms_h */
