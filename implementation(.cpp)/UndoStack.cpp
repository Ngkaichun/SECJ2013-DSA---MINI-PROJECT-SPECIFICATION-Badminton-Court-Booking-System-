#include "UndoStack.h"

// Constructor
UndoStack::UndoStack()
{
    top = nullptr;
}

// Destructor
UndoStack::~UndoStack()
{
    destroyStack();
}

// Create an empty stack
void UndoStack::createStack()
{
    destroyStack();
    top = nullptr;
}

// Check whether the stack is empty
bool UndoStack::isEmpty()
{
    return (top == nullptr);
}

// Insert a new action onto the stack
void UndoStack::push(string actionType, Booking newitem)
{
    nodeStack *newnode;

    newnode = new nodeStack;

    newnode->actionType = actionType;
    newnode->data = newitem;

    newnode->next = top;

    top = newnode;
}

// Delete the top action
bool UndoStack::pop()
{
    nodeStack *delnode;

    if (isEmpty())
    {
        return false;
    }
    else
    {
        delnode = top;

        top = delnode->next;

        delete delnode;

        return true;
    }
}

// Retrieve the top action without deleting it
bool UndoStack::stackTop(string &actionType,
                         Booking &entry)
{
    if (isEmpty())
    {
        return false;
    }

    actionType = top->actionType;
    entry = top->data;

    return true;
}

// Delete all stack nodes
void UndoStack::destroyStack()
{
    while (!isEmpty())
    {
        pop();
    }
}