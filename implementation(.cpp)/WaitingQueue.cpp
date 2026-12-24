#include "WaitingQueue.h"

// Constructor
WaitingQueue::WaitingQueue()
{
    frontPtr = NULL;
    backPtr = NULL;
}

// Destructor
WaitingQueue::~WaitingQueue()
{
    destroyQueue();
}

// Create an empty queue
void WaitingQueue::createQueue()
{
    destroyQueue();

    frontPtr = NULL;
    backPtr = NULL;
}

// Check whether the queue is empty
bool WaitingQueue::isEmpty()
{
    return (frontPtr == NULL);
}

// Insert a new item at the rear
void WaitingQueue::enQueue(WaitEntry newitem)
{
    nodeQ *newnode;

    newnode = new nodeQ;

    newnode->data = newitem;
    newnode->next = NULL;

    if (isEmpty())
    {
        frontPtr = newnode;
        backPtr = newnode;
    }
    else
    {
        backPtr->next = newnode;
        backPtr = newnode;
    }
}

// Delete an item from the front
bool WaitingQueue::deQueue(WaitEntry &deletedItem)
{
    nodeQ *delnode;

    if (isEmpty())
    {
        return false;
    }
    else
    {
        delnode = frontPtr;

        deletedItem = delnode->data;

        frontPtr = frontPtr->next;

        delete delnode;

        if (frontPtr == NULL)
        {
            backPtr = NULL;
        }

        return true;
    }
}

// Destroy all queue nodes
void WaitingQueue::destroyQueue()
{
    WaitEntry deletedItem;

    while (!isEmpty())
    {
        deQueue(deletedItem);
    }
}

// Retrieve the front item
bool WaitingQueue::getFront(WaitEntry &entry)
{
    if (isEmpty())
    {
        return false;
    }

    entry = frontPtr->data;

    return true;
}

// Retrieve the rear item
bool WaitingQueue::getRear(WaitEntry &entry)
{
    if (isEmpty())
    {
        return false;
    }

    entry = backPtr->data;

    return true;
}

// Display all waiting students
void WaitingQueue::display()
{
    nodeQ *currNode;
    int position = 1;

    if (isEmpty())
    {
        cout << "Waiting queue is empty." << endl;
        return;
    }

    currNode = frontPtr;

    cout << "\n===== WAITING LIST =====" << endl;

    while (currNode != NULL)
    {
        cout << "Position: " << position << endl;
        cout << "Matric No: "
             << currNode->data.matricNo << endl;
        cout << "Student Name: "
             << currNode->data.studentName << endl;
        cout << "Phone No: "
             << currNode->data.phoneNo << endl;
        cout << "Hall: "
             << currNode->data.hall << endl;
        cout << "Court No: "
             << currNode->data.courtNo << endl;
        cout << "Date: "
             << currNode->data.date << endl;
        cout << "Start Time: "
             << currNode->data.startTime << endl;

        cout << "------------------------" << endl;

        currNode = currNode->next;
        position++;
    }
}

// Retrieve and remove the first matching student
bool WaitingQueue::takeFirstFor(int hall, int courtNo, string date, string startTime, WaitEntry &entry)
{
    WaitingQueue tempQueue;
    WaitEntry currentEntry;

    bool found = false;

    while (!isEmpty())
    {
        deQueue(currentEntry);

        if (!found &&
            currentEntry.hall == hall &&
            currentEntry.courtNo == courtNo &&
            currentEntry.date == date &&
            currentEntry.startTime == startTime)
        {
            entry = currentEntry;
            found = true;
        }
        else
        {
            tempQueue.enQueue(currentEntry);
        }
    }

    // Restore remaining entries in original order
    while (!tempQueue.isEmpty())
    {
        tempQueue.deQueue(currentEntry);
        enQueue(currentEntry);
    }

    return found;
}