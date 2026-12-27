// File operations (Chapter 2b): ifstream, ofstream and getline with '|' as the delimiter.

#include <iostream>
#include <fstream>
#include <string>
#include "FileManager.h"
using namespace std;

FileManager::FileManager(){
    bookingFile="bookings.txt";
    waitFile="waitlist.txt";
    courtFile="courts.txt";
}

void FileManager::loadAll(BookingList &bookings, WaitingQueue &waitQueue, CourtManager &courts){
    string field;

    // ----- bookings.txt -----
    ifstream inBook(bookingFile.c_str());
    if(inBook){
        Booking b;
        while(getline(inBook, b.bookingID, '|')){
            getline(inBook, b.matricNo, '|');
            getline(inBook, b.studentName, '|');
            getline(inBook, b.phoneNo, '|');
            getline(inBook, field, '|');  b.hall=stoi(field);
            getline(inBook, field, '|');  b.courtNo=stoi(field);
            getline(inBook, b.date, '|');
            getline(inBook, b.startTime);   // last field ends at '\n'
            bookings.InsertNode(b);
        }
        inBook.close();
    }

    // ----- waitlist.txt (front of the queue first, so FIFO order is kept) -----
    ifstream inWait(waitFile.c_str());
    if(inWait){
        WaitEntry w;
        while(getline(inWait, w.matricNo, '|')){
            getline(inWait, w.studentName, '|');
            getline(inWait, w.phoneNo, '|');
            getline(inWait, field, '|');  
            w.hall=stoi(field);
            getline(inWait, field, '|');  
            w.courtNo=stoi(field);
            getline(inWait, w.date, '|');
            getline(inWait, w.startTime);
            waitQueue.enQueue(w);
        }
        inWait.close();
    }

    // ----- courts.txt (hall|court|Open or Maintenance) -----
    ifstream inCourt(courtFile.c_str());
    if(inCourt){
        string hallStr, courtStr, status;
        while(getline(inCourt, hallStr, '|')){
            getline(inCourt, courtStr, '|');
            getline(inCourt, status);
            courts.setMaintenance(stoi(hallStr), stoi(courtStr), status=="Maintenance");
        }
        inCourt.close();
    }
}

void FileManager::saveAll(const BookingList &bookings, WaitingQueue &waitQueue, CourtManager &courts){
    // ----- bookings.txt -----
    ofstream outBook(bookingFile.c_str());
    if(!outBook){
        cout<<"Error: cannot write "<<bookingFile<<endl;
        return;
    }

    Booking arr[MAX_BOOKINGS];
    int n=bookings.toArray(arr);
    for(int i=0;i<n;i++){
        outBook<<arr[i].bookingID<<'|'<<arr[i].matricNo<<'|'<<arr[i].studentName<<'|'
               <<arr[i].phoneNo<<'|'<<arr[i].hall<<'|'<<arr[i].courtNo<<'|'
               <<arr[i].date<<'|'<<arr[i].startTime<<'\n';
    }
    outBook.close();

    // ----- waitlist.txt -----
    // Use only queue operations: deQueue every entry, write it, enQueue it into a
    // temporary queue, then move everything back so the order is unchanged.
    ofstream outWait(waitFile.c_str());
    WaitingQueue tempQueue;
    WaitEntry w;

    while(waitQueue.deQueue(w)){
        outWait<<w.matricNo<<'|'<<w.studentName<<'|'<<w.phoneNo<<'|'<<w.hall<<'|'
               <<w.courtNo<<'|'<<w.date<<'|'<<w.startTime<<'\n';
        tempQueue.enQueue(w);
    }
    while(tempQueue.deQueue(w)){
        waitQueue.enQueue(w);
    }
    outWait.close();

    // ----- courts.txt -----
    ofstream outCourt(courtFile.c_str());
    for(int h=1;h<=NUM_HALLS;h++){
        for(int c=1;c<=COURTS_PER_HALL;c++){
            outCourt<<h<<'|'<<c<<'|'<<(courts.isOpen(h,c) ? "Open" : "Maintenance")<<'\n';
        }
    }
    outCourt.close();
}