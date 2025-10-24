#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <chrono>
#include <cmath>

#include "MyStack.h"
#include "MyQueue.h"
#include "PostfixEvaluator.h"
#include "InfixToPostfix.h"
#include "LinkedListAlgorithms.h"

std::vector<std::string> parseCommands(const std::string& line)
{
    std::vector<std::string> commands;
    std::istringstream iss(line);
    std::string command;
    while (iss >> command)
    {
        commands.push_back(command);
    }
    return commands;
}

void processStackCommands(const std::vector<std::string>& commands, MyStack& stack)
{
    for (const std::string& cmd : commands)
    {
        if (cmd == "1")
        {
            std::cout << "Processing Push command..." << std::endl;
        }
    }
}

void processStackFile(const std::string& filename, MyStack& stack)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error opening file: " << filename << std::endl;
        return;
    }

    std::string line;
    std::getline(file, line);
    file.close();

    std::vector<std::string> tokens = parseCommands(line);

    auto start = std::chrono::high_resolution_clock::now();

    for (size_t i = 0; i < tokens.size(); ++i)
    {
        const std::string& token = tokens[i];
        if (token == "1")
        {
            if (i + 1 < tokens.size())
            {
                std::string pushValue = tokens[++i];
                size_t commaPos = pushValue.find(',');
                if (commaPos != std::string::npos)
                {
                    std::string value = pushValue.substr(commaPos + 1);
                    stack.Push(value);
                    std::cout << "Pushed: " << value << std::endl;
                }
                else
                {
                    std::cout << "Error: Expected format '1,value' but got '" << pushValue << "'" << std::endl;
                }
            }
            else
            {
                std::cout << "Error: Push command expects a value." << std::endl;
            }
        }
        else if (token == "2")
        {
            std::string popped = stack.Pop();
            if (!popped.empty())
            {
                std::cout << "Popped: " << popped << std::endl;
            }
        }
        else if (token == "3")
        {
            std::string topVal = stack.Top();
            if (!topVal.empty())
            {
                std::cout << "Top: " << topVal << std::endl;
            }
        } else if (token == "4")
        {
            std::cout << "Is Empty: " << (stack.isEmpty() ? "true" : "false") << std::endl;
        }
        else if (token == "5")
        {
            stack.Print();
        }
        else
        {
            size_t commaPos = token.find(',');
            if (commaPos != std::string::npos)
            {
                std::string cmd_part = token.substr(0, commaPos);
                if (cmd_part == "1")
                {
                    std::string value = token.substr(commaPos + 1);
                    stack.Push(value);
                    std::cout << "Pushed (from combined token): " << value << std::endl;
                }
                else
                {
                     std::cout << "Unknown combined command: " << cmd_part << std::endl;
                }
            }
            else
            {
                 std::cout << "Unknown command: " << token << std::endl;
            }
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "Time taken for stack operations: " << duration.count() << " microseconds." << std::endl;
}


void processQueueFile(const std::string& filename, MyQueue& queue)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error opening file: " << filename << std::endl;
        return;
    }

    std::string line;
    std::getline(file, line);
    file.close();

    std::vector<std::string> tokens = parseCommands(line);

    auto start = std::chrono::high_resolution_clock::now();

    for (size_t i = 0; i < tokens.size(); ++i)
    {
        const std::string& token = tokens[i];
        if (token == "1")
        {
            if (i + 1 < tokens.size())
            {
                std::string enqueueValue = tokens[++i];
                size_t commaPos = enqueueValue.find(',');
                if (commaPos != std::string::npos)
                {
                    std::string value = enqueueValue.substr(commaPos + 1);
                    queue.Enqueue(value);
                    std::cout << "Enqueued: " << value << std::endl;
                }
                else
                {
                    std::cout << "Error: Expected format '1,value' but got '" << enqueueValue << "'" << std::endl;
                }
            }
            else
            {
                std::cout << "Error: Enqueue command expects a value." << std::endl;
            }
        }
        else if (token == "2")
        {
            std::string dequeued = queue.Dequeue();
            if (!dequeued.empty())
            {
                std::cout << "Dequeued: " << dequeued << std::endl;
            }
        }
        else if (token == "3")
        {
            std::string frontVal = queue.Front();
            if (!frontVal.empty())
            {
                std::cout << "Front: " << frontVal << std::endl;
            }
        }
        else if (token == "4")
        {
            std::cout << "Is Empty: " << (queue.isEmpty() ? "true" : "false") << std::endl;
        }
        else if (token == "5")
        {
            queue.Print();
        }
        else
        {
            size_t commaPos = token.find(',');
            if (commaPos != std::string::npos)
            {
                std::string cmd_part = token.substr(0, commaPos);
                if (cmd_part == "1")
                {
                    std::string value = token.substr(commaPos + 1);
                    queue.Enqueue(value);
                    std::cout << "Enqueued (from combined token): " << value << std::endl;
                }
                else
                {
                     std::cout << "Unknown combined command: " << cmd_part << std::endl;
                }
            }
            else
            {
                 std::cout << "Unknown command: " << token << std::endl;
            }
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "Time taken for queue operations: " << duration.count() << " microseconds." << std::endl;
}


int main()
{
    std::cout << "=== Starting Lab 3: Dynamic Structures ===" << std::endl;

    std::cout << "\n--- Testing MyStack ---" << std::endl;
    MyStack myStack;
    processStackFile("input_stack.txt", myStack);

    std::cout << "\n--- Testing MyQueue ---" << std::endl;
    MyQueue myQueue;
    processQueueFile("input_queue.txt", myQueue);

    std::cout << "\n--- Testing LinkedList Algorithms ---" << std::endl;
    std::vector<int> vec = {1, 2, 3, 2, 4};
    Node* list = createListFromVector(vec);
    std::cout << "Original List: ";
    printList(list);

    list = reverseList(list);
    std::cout << "Reversed List: ";
    printList(list);

    list = moveLastToFirst(list);
    std::cout << "After moving last to first: ";
    printList(list);

    int uniqueCount = countUniqueIntegers(list);
    std::cout << "Count of unique integers: " << uniqueCount << std::endl;

    list = removeDuplicates(list);
    std::cout << "After removing duplicates: ";
    printList(list);

    deleteList(list);

    std::cout << "\n--- Testing Postfix Evaluation ---" << std::endl;
    std::ifstream postfixFile("postfix.txt");
    if (postfixFile.is_open())
    {
        std::string postfixLine;
        std::getline(postfixFile, postfixLine);
        postfixFile.close();

        std::vector<std::string> postfixTokens = parseCommands(postfixLine);
        try
        {
            double result = evaluatePostfix(postfixTokens);
            std::cout << "Postfix Expression: " << postfixLine << std::endl;
            std::cout << "Result: " << result << std::endl;
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error evaluating postfix: " << e.what() << std::endl;
        }
    }
    else
    {
        std::cout << "Could not open postfix.txt. Skipping postfix evaluation." << std::endl;
    }

    std::cout << "\n--- Testing Infix to Postfix Conversion ---" << std::endl;
    std::ifstream infixFile("infix.txt");
    if (infixFile.is_open())
    {
        std::string infixLine;
        std::getline(infixFile, infixLine);
        infixFile.close();

        try
        {
            std::vector<std::string> postfixResult = infixToPostfix(infixLine);
            std::cout << "Infix Expression: " << infixLine << std::endl;
            std::cout << "Postfix Expression: ";
            for (const std::string& token : postfixResult)
            {
                std::cout << token << " ";
            }
            std::cout << std::endl;
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error converting infix: " << e.what() << std::endl;
        }
    }
    else
    {
        std::cout << "Could not open infix.txt. Skipping infix conversion." << std::endl;
    }

    std::cout << "\n=== Lab 3 Completed ===" << std::endl;
    return 0;
}
