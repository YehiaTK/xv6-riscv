#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"


int
main(int argc, char *argv[])
{


    if (strcmp(argv[1], "?") == 0 || argc != 2)
    {
        printf("Usage: sleep <Number of ticks>\n");
        exit(0);
    }

    int ticks = atoi(argv[1]);

    if (ticks >= 0) {
        sleep(ticks);
        exit(0);
    }
    else
    {
        printf("Enter a valid non-negative number.\n");
        exit(1);
    }
}
