#ifndef DLLIST_H
#define DLLIST_H

#include <stdio.h>
#include <iostream>

enum direction
{
    forward,
    backward
};

class Object
{

public:
    Object()
    {
        // Constructor logic accessible only to derived classes
    }

    // Note: A virtual destructor is often good practice for polymorphic base classes
    virtual ~Object() = default;

    Object *prev = nullptr;
    Object *next = nullptr;

    virtual void print() = 0;
};

template <typename T>
class Node : public Object
{
public:
    T data;
    Node(T value) : data(value) {}
    ~Node() {}
    void print() override
    {
        std::cout << data << " ";
    }
};

class dlList
{

public:
    Object *head = nullptr; // Global pointer to the head of the list
    Object *tail = nullptr; // Global pointer to the tail of the list

    dlList() : head(nullptr), tail(nullptr) {};

    ~dlList()
    {
        Object *current = head;
        Object *nextNode = nullptr;
        while (current != nullptr)
        {                             // Traverse until the end of the list
            nextNode = current->next; // Store the next node before deleting the current node
            delete current;           // Delete the current node
            current = nextNode;       // Move to the next node
        }
    };

    void listPrint(direction dir = forward)
    {
        Object *current = dir == forward ? head : tail;
        while (current != nullptr)
        {                     // Traverse until the end of the list
            current->print(); // Print the data of the current node
            current = dir == forward ? current->next : current->prev;
        }
        std::cout << std::endl; // Print a newline after printing all nodes
    }

    template <typename T>
    Object *searchNodeInList(T value)
    {
        Object *current = head;
        while (current != nullptr)
        {
            Node<T> *theNode = dynamic_cast<Node<T> *>(current);
            if (theNode == nullptr || theNode->data != value)
                current = current->next;
            else
                return current;
        }
        return nullptr;
    }

    template <typename T>
    void insertAfterNode(Object *node, T value)
    {
        Object *newNode = new Node<T>(value);
        Object *nodeAfterNode = node->next;
        if (node != tail)
            nodeAfterNode->prev = newNode;
        else
            tail = newNode;
        newNode->next = nodeAfterNode;
        newNode->prev = node;
        node->next = newNode;
    }

    template <typename T>
    void insertBeforeNode(Object *node, T value)
    {
        Object *newNode = new Node<T>(value);
        Object *nodeBeforeNode = node->prev;
        if (node != head)
            nodeBeforeNode->next = newNode;
        else
            head = newNode;
        newNode->next = node;
        newNode->prev = nodeBeforeNode;
        node->prev = newNode;
    }

    template <typename T>
    void listAppend(T value)
    { // If the list is empty
        if (head == nullptr)
        {
            Object *newNode = new Node<T>(value); // Create a new node with the given value
            head = newNode;
            tail = newNode;
        }
        else
        {
            // If the list is not empty
            insertAfterNode(tail, value);
        }
    }

    void deleteNode(Object *node)
    {
        Object *nodeBeforeNode = node->prev;
        Object *nodeAfterNode = node->next;
        if (node != head)
            nodeBeforeNode->next = nodeAfterNode;
        else
            head = nodeAfterNode;
        if (node != tail)
            nodeAfterNode->prev = nodeBeforeNode;
        else
            tail = nodeBeforeNode;
        delete node;
    }
};

#endif // DLLIST_H