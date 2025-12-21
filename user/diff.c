#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

#define MAX_LINE 512

// Read a single line from fd into buf.
// Returns number of bytes read, or 0 on EOF.
int getline(int fd, char *buf) {
  int n = 0;
  char c;

  while (read(fd, &c, 1) == 1) {
    buf[n++] = c;
    if (c == '\n' || n == MAX_LINE - 1)
      break;
  }

  buf[n] = '\0';
  return n;
}

int
main(int argc, char *argv[])
{
  if (argc != 3) {
    printf("Usage: diff <file1> <file2>\n");
    exit(1);
  }

  int fd1 = open(argv[1], O_RDONLY);
  if (fd1 < 0) {
    printf("diff: cannot open %s\n", argv[1]);
    exit(1);
  }

  int fd2 = open(argv[2], O_RDONLY);
  if (fd2 < 0) {
    printf("diff: cannot open %s\n", argv[2]);
    close(fd1);
    exit(1);
  }

  char line1[MAX_LINE], line2[MAX_LINE];
  int len1, len2;
  int lineNo = 1;
  int identical = 1;

  while (1) {
    len1 = getline(fd1, line1);
    len2 = getline(fd2, line2);

    if (len1 == 0 && len2 == 0)
      break;

    if (len1 > 0 && len2 > 0) {
      // Both files have a line -> compare
      if (strcmp(line1, line2) != 0) {
        identical = 0;
        printf("Line %d differs:\n", lineNo);
        printf("< %s", line1);
        printf("> %s", line2);
      }
    } else if (len1 > 0) {
      // Only file1 has a line
      identical = 0;
      printf("Line %d only in %s:\n", lineNo, argv[1]);
      printf("< %s", line1);
    } else if (len2 > 0) {
      // Only file2 has a line
      identical = 0;
      printf("Line %d only in %s:\n", lineNo, argv[2]);
      printf("> %s", line2);
    }

    lineNo++;
  }

  if (identical)
    printf("Files are identical\n");

  close(fd1);
  close(fd2);
  exit(0);
}
