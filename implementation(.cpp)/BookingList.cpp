// BookingList.cpp
// Implementation of the singly linked list of bookings (Chapter 7 style, as in Lab 3).
// The list is always kept in ascending bookingID order.

#include <iostream>
#include <iomanip>
#include <string>
#include "BookingList.h"
using namespace std;

// Constructor: the list is empty initially
BookingList::BookingList(){
    head=nullptr;
    count=0;
}

// Destructor: release all the memory used by the list
BookingList::~BookingList(){
    BookingNode* currNode=head;
    BookingNode* nextNode=nullptr;

    while(currNode!=nullptr){
        nextNode=currNode->next;    // save next before deleting
        delete currNode;
        currNode=nextNode;
    }

    head=nullptr;
    count=0;
}

bool BookingList::IsEmpty() const{
    return head==nullptr;
}

int BookingList::getCount() const{
    return count;
}

// Insert a booking so the list stays in ascending bookingID order
BookingNode* BookingList::InsertNode(const Booking &b){
    int currIndex=0;
    BookingNode* currNode=head;
    BookingNode* prevNode=nullptr;

    // Try to locate the index of the node being inserted
    while(currNode && b.bookingID>currNode->data.bookingID){
        prevNode=currNode;
        currNode=currNode->next;
        currIndex++;
    }

    BookingNode* newNode=new BookingNode;
    newNode->data=b;

    // Insert as first element
    if(currIndex==0){
        newNode->next=head;
        head=newNode;
    }

    // Insert after prevNode
    else{
        newNode->next=prevNode->next;
        prevNode->next=newNode;
    }

    count++;
    return newNode;
}

// Search for a booking by ID.
// Returns its position (starting at 1) and passes the booking back through b, or returns 0.
int BookingList::FindNode(const string &bookingID, Booking &b) const{
    BookingNode* currNode=head;
    int currIndex=1;

    while(currNode && currNode->data.bookingID!=bookingID){
        currNode=currNode->next;
        currIndex++;
    }

    if(currNode){
        b=currNode->data;
        return currIndex;
    }

    else{
        return 0;
    }
}

// Delete a booking by ID.
// Returns its former position and passes the deleted booking back through b, or returns 0.
int BookingList::DeleteNode(const string &bookingID, Booking &b){
    BookingNode* prevNode=nullptr;
    BookingNode* currNode=head;
    int currIndex=1;

    // Try to find the node with the matching booking ID
    while(currNode && currNode->data.bookingID!=bookingID){
        prevNode=currNode;
        currNode=currNode->next;
        currIndex++;
    }

    if(currNode){
        b=currNode->data;

        // Delete the node in the middle or at the end of the list
        if(prevNode){
            prevNode->next=currNode->next;
            delete currNode;
        }

        // Delete the first node
        else{
            head=currNode->next;
            delete currNode;
        }

        count--;
        return currIndex;
    }

    return 0;
}

// Print one booking as a table row
static void printBookingRow(const Booking &b){
    cout<<left<<setw(8)<<b.bookingID
        <<setw(12)<<b.matricNo
        <<setw(22)<<b.studentName
        <<"H"<<b.hall<<"-C"<<b.courtNo<<"   "
        <<setw(12)<<b.date
        <<b.startTime<<"-"<<b.startTime.substr(0,2)<<":50"<<endl;
}

static void printBookingHeader(){
    cout<<left<<setw(8)<<"ID"
        <<setw(12)<<"Matric No"
        <<setw(22)<<"Name"
        <<setw(9)<<"Court"
        <<setw(12)<<"Date"
        <<"Time"<<endl;
    cout<<string(75,'-')<<endl;
}

// Print every booking and the number of bookings
void BookingList::DisplayList() const{
    BookingNode* currNode=head;

    if(currNode==nullptr){
        cout<<"No bookings yet."<<endl;
        return;
    }

    printBookingHeader();

    // Start at head and follow each next pointer
    while(currNode!=nullptr){
        printBookingRow(currNode->data);
        currNode=currNode->next;
    }

    cout<<"Number of bookings: "<<count<<endl;
}

// Print only the bookings of one student
void BookingList::DisplayByStudent(const string &matricNo) const{
    BookingNode* currNode=head;
    int num=0;

    while(currNode!=nullptr){
        if(currNode->data.matricNo==matricNo){
            if(num==0){
                printBookingHeader();
            }
            printBookingRow(currNode->data);
            num++;
        }
        currNode=currNode->next;
    }

    if(num==0){
        cout<<"You have no bookings."<<endl;
    }
    else{
        cout<<"Number of bookings: "<<num<<endl;
    }
}

// True if the court is already booked for that date and time
bool BookingList::isSlotTaken(int hall, int courtNo, const string &date, const string &startTime) const{
    BookingNode* currNode=head;

    while(currNode!=nullptr){
        if(currNode->data.hall==hall && currNode->data.courtNo==courtNo &&
           currNode->data.date==date && currNode->data.startTime==startTime){
            return true;
        }
        currNode=currNode->next;
    }

    return false;
}

// Number of slots a student has booked on one date (for the 3-per-day rule)
int BookingList::countByStudent(const string &matricNo, const string &date) const{
    BookingNode* currNode=head;
    int num=0;

    while(currNode!=nullptr){
        if(currNode->data.matricNo==matricNo && currNode->data.date==date){
            num++;
        }
        currNode=currNode->next;
    }

    return num;
}

// Copy all bookings into arr (in bookingID order) for searching and sorting
int BookingList::toArray(Booking arr[]) const{
    BookingNode* currNode=head;
    int n=0;

    while(currNode!=nullptr && n<MAX_BOOKINGS){
        arr[n]=currNode->data;
        n++;
        currNode=currNode->next;
    }

    return n;
}

// Next unused ID: the list is sorted by ID, so the last node holds the highest one
string BookingList::generateNextID() const{
    int highest=0;
    BookingNode* currNode=head;

    while(currNode!=nullptr){
        int num=stoi(currNode->data.bookingID.substr(1));   // "B0007" -> 7
        if(num>highest){
            highest=num;
        }
        currNode=currNode->next;
    }

    string digits=to_string(highest+1);
    while(digits.length()<4){
        digits="0"+digits;          // pad to 4 digits
    }

    return "B"+digits;
}