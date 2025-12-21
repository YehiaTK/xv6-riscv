#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

char buf[512];

void wc(int fd, char *name, int show_l, int show_w, int show_c, int show_L)
{
  int i, n;
  int l = 0, w = 0, c = 0, inword = 0;
  int longest = 0, current_len = 0;

  while((n = read(fd, buf, sizeof(buf))) > 0){
    for(i=0; i<n; i++){
      c++;
      current_len++;
      if(buf[i] == '\n'){
        l++;
        if(current_len - 1 > longest)
          longest = current_len - 1;
        current_len = 0;
      }
      if(strchr(" \r\t\n\v", buf[i]))
        inword = 0;
      else if(!inword){
        w++;
        inword = 1;
      }
    }
  }

  if(n < 0){
    printf("wc: read error\n");
    exit(1);
  }

  if(current_len > longest)
    longest = current_len;

  printf("%d %d %d %d %s\n",
    show_l ? l : 0,
    show_w ? w : 0,
    show_c ? c : 0,
    show_L ? longest : 0,
    name);
}

int main(int argc, char *argv[])
{
  int fd, i;
  int show_l = 1, show_w = 1, show_c = 1, show_L = 1;

  if(argc < 2 || strcmp(argv[1], "?") == 0){
    printf("Usage: wc <file name>\n");
    exit(0);
  }

  int arg_index = 1;
  while(arg_index < argc && argv[arg_index][0] == '-'){
    char *opt = argv[arg_index] + 1;
    while(*opt){
      if(*opt == 'l') show_l = 1;
      else if(*opt == 'w') show_w = 1;
      else if(*opt == 'c') show_c = 1;
      else if(*opt == 'L') show_L = 1;
      opt++;
    }
    arg_index++;
  }

  if(arg_index >= argc){
    wc(0, "", show_l, show_w, show_c, show_L);
    exit(0);
  }

  for(i = arg_index; i < argc; i++){
    if((fd = open(argv[i], O_RDONLY)) < 0){
      printf("wc: cannot open %s\n", argv[i]);
      exit(1);
    }
    wc(fd, argv[i], show_l, show_w, show_c, show_L);
    close(fd);
  }

  exit(0);
}
