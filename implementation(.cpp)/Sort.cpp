// Member C: merge sort and insertion sort (Chapter 5).
#include <string>
#include <cctype>
#include "Sort.h"
using namespace std;

// Lower-case copy, so "ali" and "Ali" sort together
static string toLowerText(string s){
    for(size_t i=0;i<s.length();i++){
        s[i]=(char)tolower((unsigned char)s[i]);
    }
    return s;
}

// True if a comes strictly before b by date, then time
static bool earlier(const Booking &a, const Booking &b){
    if(a.date!=b.date){
        return a.date<b.date;
    }
    return a.startTime<b.startTime;
}

// True if a comes strictly before b for the chosen key
static bool comesBefore(const Booking &a, const Booking &b, int key){
    if(key==BY_NAME){
        return toLowerText(a.studentName)<toLowerText(b.studentName);
    }
    if(a.hall!=b.hall){
        return a.hall<b.hall;
    }
    return a.courtNo<b.courtNo;
}

// Merge the sorted halves arr[first..mid] and arr[mid+1..last]
void merge(Booking arr[], int first, int mid, int last){
    Booking tempArray[MAX_BOOKINGS];
    int first1=first, last1=mid;
    int first2=mid+1, last2=last;
    int index=first1;

    while(first1<=last1 && first2<=last2){
        // take from the right half only if it is strictly earlier (stable sort)
        if(earlier(arr[first2], arr[first1])){
            tempArray[index++]=arr[first2++];
        }
        else{
            tempArray[index++]=arr[first1++];
        }
    }
    while(first1<=last1){
        tempArray[index++]=arr[first1++];
    }
    while(first2<=last2){
        tempArray[index++]=arr[first2++];
    }
    for(index=first;index<=last;index++){
        arr[index]=tempArray[index];
    }
}

// O(n log n)
void mergeSort(Booking arr[], int first, int last){
    if(first<last){
        int mid=(first+last)/2;
        mergeSort(arr, first, mid);
        mergeSort(arr, mid+1, last);
        merge(arr, first, mid, last);
    }
}

// O(n^2) worst case, O(n) if already sorted
void insertionSort(Booking arr[], int n, int key){
    for(int pass=1;pass<n;pass++){
        Booking item=arr[pass];
        int insertIndex=pass;

        while(insertIndex>0 && comesBefore(item, arr[insertIndex-1], key)){
            arr[insertIndex]=arr[insertIndex-1];
            insertIndex--;
        }
        arr[insertIndex]=item;
    }
}
