#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

// The maximum path length is defined by xv6. We choose a conservative size.
#define MAX_PATH 512

// Recursive function to search for a file
void find(char *path, const char *target_name) {
    char buf[MAX_PATH], *p;
    int fd;
    struct dirent de;
    struct stat st;

    // 1. Open the directory
    if ((fd = open(path, 0)) < 0) {
        fprintf(2, "find: cannot open %s\n", path);
        return;
    }

    // 2. Get status (stat) of the directory/file
    if (fstat(fd, &st) < 0) {
        fprintf(2, "find: cannot stat %s\n", path);
        close(fd);
        return;
    }

    // Check if it's a directory
    if (st.type != T_DIR) {
        // If the starting path is not a directory, just check if it matches the name
        // (Though the program is intended to start on a directory, this is robust)
        if (strcmp(path + strlen(path) - strlen(target_name), target_name) == 0) {
            printf("%s\n", path);
        }
        close(fd);
        return;
    }

    // 3. Build the buffer for new paths
    // Copy the current path into the buffer
    if (strlen(path) + 1 + DIRSIZ + 1 > MAX_PATH) {
        fprintf(2, "find: path too long\n");
        close(fd);
        return;
    }
    strcpy(buf, path);

    // Set 'p' to point to the end of the current path, ready for adding filename
    p = buf + strlen(buf);
    // Add a trailing slash if one is not already present
    *p++ = '/';

    // 4. Read directory entries and recurse
    while (read(fd, &de, sizeof(de)) == sizeof(de)) {
        // Skip unused directory entries (inum == 0)
        if (de.inum == 0)
            continue;

        // Skip "." (current directory) and ".." (parent directory)
        if (strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
            continue;

        // Copy filename (de.name) into the path buffer (buf)
        // Ensure the filename is null-terminated at the end of the buffer
        memmove(p, de.name, DIRSIZ);
        p[DIRSIZ] = 0;

        // Check the stat of the new, full path
        if (stat(buf, &st) < 0) {
            fprintf(2, "find: cannot stat %s\n", buf);
            continue;
        }

        // Check if the current file name matches the target name
        if (strcmp(de.name, target_name) == 0) {
            printf("%s\n", buf);
        }

        // If it's a directory, recursively call find
        if (st.type == T_DIR) {
            find(buf, target_name);
        }
    }

    close(fd);
}

int
main(int argc, char *argv[])
{
    char *start_dir;
    char *target_name;

    if (strcmp(argv[1], "?") == 0)
    {
      printf("Usage: find <filename>\n");
      printf("       find <starting_directory> <filename>\n");
      exit(1);
    }

    // Check for corect number of arguments
    if (argc == 3) {
        // Usage: find <starting_directory> <filename>
        start_dir = argv[1];
        target_name = argv[2];
    } else if (argc == 2) {
        // Usage: find <filename>
        // Assume starting directory is the current directory ('.')
        start_dir = ".";
        target_name = argv[1];
    } else {
        printf("Usage: find <filename>\n");
        printf("       find <starting_directory> <filename>\n");
        exit(1);
    }

    // argv[1] or '.' is the starting directory
    // argv[2] or argv[1] is the filename to search for
    find(start_dir, target_name);

    exit(0);
}
