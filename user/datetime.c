#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    struct datetime dt;

    if(argc > 1 && strcmp(argv[1],"?")==0)
    {
        printf("Usage: Displays current date and time\n");
        exit(0);
    }

    // Call datetime system call with address of dt structure
    if(datetime(&dt) < 0)
    {
        printf("datetime system call failed\n");
        exit(1);
    }

    // Print the date and time
    printf("Date: %d-%d-%d\n", dt.year, dt.month, dt.day);
    printf("Time: %d:%d:%d\n", dt.hour, dt.minute, dt.second);

    exit(0);
}
