#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{



if (strcmp(argv[1], "?") == 0 || argc != 3)
{
        printf("Usage: add 'First Number' 'Second Number'\n");
        exit(0);

}

int num1 = atoi(argv[1]);
int num2 = atoi(argv[2]);

int sum = num1 + num2;
printf("Your sum is %d\n",sum);

  exit(0);
}
