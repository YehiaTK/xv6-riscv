#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
if(strcmp(argv[1],"?")==0 || argc > 2)
  {
    printf("Usage: rando\n");
    printf("        Prints a random number\n");
    exit(0);
  }

printf("%d\n",rando());

  exit(0);
}
