#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(strcmp(argv[1],"?")==0)
  {
    printf("Usage: Checks how long the OS has been running\n");
    exit(0);
  }

printf("%d Ticks\n",uptime());
  exit(0);
}
