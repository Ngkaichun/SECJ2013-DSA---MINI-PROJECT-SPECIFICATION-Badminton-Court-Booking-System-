#ifndef UNDOSTACK_H
#define UNDOSTACK_H

#include <iostream>
#include <string>
#include "Booking.h"

using namespace std;

// Stack node
class nodeStack
{
    public:
        string actionType;
        Booking data;
        nodeStack *next;
};

// Linked Stack
class UndoStack
{
    private:
        nodeStack *top;

    public:
        UndoStack();
        ~UndoStack();

        UndoStack(const UndoStack&) = delete;
        UndoStack& operator=(const UndoStack&) = delete;

        void createStack();
        void destroyStack();

        bool isEmpty();

        void push(string actionType, Booking newitem);
        bool pop();

        bool stackTop(string &actionType, Booking &entry);
};

#endif