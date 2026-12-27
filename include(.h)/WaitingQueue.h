#ifndef WAITINGQUEUE_H
#define WAITINGQUEUE_H

#include <iostream>
#include <string>

using namespace std;

// Store waiting student information
class WaitEntry
{
    public:
        string matricNo;
        string studentName;
        string phoneNo;
        int hall;
        int courtNo;
        string date;
        string startTime;
};

// Queue node
class nodeQ
{
    public:
        WaitEntry data;
        nodeQ *next;
};

// Linked Queue
class WaitingQueue
{
    private:
        nodeQ *frontPtr;
        nodeQ *backPtr;

    public:
        WaitingQueue();
        ~WaitingQueue();

        WaitingQueue(const WaitingQueue&) = delete;
        WaitingQueue& operator=(const WaitingQueue&) = delete;

        void createQueue();
        void destroyQueue();

        bool isEmpty();

        void enQueue(WaitEntry newitem);
        bool deQueue(WaitEntry &deletedItem);

        bool getFront(WaitEntry &entry);
        bool getRear(WaitEntry &entry);

        void display();

        bool takeFirstFor(int hall, int courtNo,
                        string date, string startTime,
                        WaitEntry &entry);
};

#endif