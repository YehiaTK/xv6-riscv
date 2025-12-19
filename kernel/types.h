#ifndef TYPES_H
#define TYPES_H

// Your existing types.h content here...
typedef unsigned int   uint;
typedef unsigned short ushort;
typedef unsigned char  uchar;

typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned int  uint32;
typedef unsigned long uint64;

typedef uint64 pde_t;

// Structure to hold date and time information
struct datetime {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
};

#endif // TYPES_H
