// Loads and saves all data in plain text files, fields separated by '|'.
#ifndef FILEMANAGER_H
#define FILEMANAGER_H
 
#include <string>
#include "BookingList.h"
#include "WaitingQueue.h"
#include "CourtManager.h"
using namespace std;
 
class FileManager
{
    private:
        string bookingFile;     // bookings.txt
        string waitFile;        // waitlist.txt
        string courtFile;       // courts.txt
 
    public:
        FileManager();
 
        // Load everything at program start (missing files are treated as empty)
        void loadAll(BookingList &bookings, WaitingQueue &waitQueue, CourtManager &courts);
 
        // Save everything (on exit and after each change)
        void saveAll(const BookingList &bookings, WaitingQueue &waitQueue, CourtManager &courts);
};
 
#endif