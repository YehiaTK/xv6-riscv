#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(strcmp(argv[1],"?")==0)
  {
    printf("Usage: Counts keyboard presses since the OS start\n");
    exit(0);
  }

printf("%d\n",kbdint());

  exit(0);
}
