#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
if(strcmp(argv[1],"?")==0)
  {
    printf("Usage: Counts total system calls since OS start\n");
    exit(0);
  }

printf("%d\n",countsyscall());

  exit(0);
}
