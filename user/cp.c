#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h" // Needed for file flags O_RDONLY, O_WRONLY, O_CREATE, O_TRUNC

// Define standard file flags, which might not be explicitly included in all xv6 setups
#define O_RDONLY 0x000
#define O_WRONLY 0x001
#define O_CREATE 0x200
#define O_TRUNC  0x400 // Truncate file to zero length if it exists

// Define the buffer size for chunked reading and writing
#define BUFFER_SIZE 512

/**
 * Copies the contents of the source file to the destination file.
 * * @param source_path The path to the file to be copied (read).
 * @param dest_path The path for the new file (will be created/overwritten/written to).
 */
void
cp(char *source_path, char *dest_path)
{
    int fd_source, fd_dest;
    char buffer[BUFFER_SIZE];
    int n;

    // 1. Open the source file for reading (O_RDONLY)
    if ((fd_source = open(source_path, O_RDONLY)) < 0) {
        // Use fprintf(2, ...) to write error message to standard error (fd 2)
        fprintf(2, "cp: cannot open source file %s\n", source_path);
        exit(1);
    }

    // 2. Open/Create the destination file for writing.
    // O_WRONLY: Write-only access.
    // O_CREATE: Create the file if it does not exist.
    // O_TRUNC: Ensure that if the file already exists, its contents are cleared (truncated to zero length).
    if ((fd_dest = open(dest_path, O_WRONLY | O_CREATE | O_TRUNC)) < 0) {
        fprintf(2, "cp: cannot open/create destination file %s\n", dest_path);
        close(fd_source);
        exit(1);
    }

    // 3. Read loop: Read from source, write to destination in chunks
    while ((n = read(fd_source, buffer, sizeof(buffer))) > 0) {
        // 'n' is the number of bytes successfully read.
        // We ensure that the write call successfully writes all 'n' bytes.
        if (write(fd_dest, buffer, n) != n) {
            fprintf(2, "cp: error writing to destination file %s\n", dest_path);
            close(fd_source);
            close(fd_dest);
            exit(1);
        }
    }

    // 4. Check if the loop terminated due to a read error (n < 0)
    if (n < 0) {
        fprintf(2, "cp: error reading from source file %s\n", source_path);
        close(fd_source);
        close(fd_dest);
        exit(1);
    }

    // 5. Close file descriptors
    close(fd_source);
    close(fd_dest);
}

int
main(int argc, char *argv[])
{
    // Check for correct number of arguments: cp <source> <destination>
    if (argc != 3 || strcmp(argv[1], "?") == 0) {
        fprintf(2, "Usage: cp <source_file> <destination_file>\n");
        exit(1);
    }

    // argv[1] is the source file
    // argv[2] is the destination file
    cp(argv[1], argv[2]);

    exit(0);
}
