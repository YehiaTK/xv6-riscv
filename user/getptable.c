#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{

  if(strcmp(argv[1],"?")==0)
  {
    printf("Usage: getptable\n");
    printf("       PID PPID STATE SIZE NAME\n");
    exit(0);
  }
getptable();
exit(0);
}
