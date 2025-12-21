#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
if(strcmp(argv[1],"?")==0)
  {
    printf("Usage: Get parent PID of current process\n");
    exit(0);
  }

printf("%d\n",getppid());

  exit(0);
}
