#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

// Define standard file flags, which might not be explicitly included in all xv6 setups
#define O_RDONLY 0x000
#define O_WRONLY 0x001
#define O_CREATE 0x200
#define O_TRUNC  0x400 // Truncate file to zero length if it exists

/**
 * Creates or updates a file and optionally writes content to it.
 * Usage: touch <filename> [content word 1] [content word 2] ...
 */
int
main(int argc, char *argv[])
{
    int fd;
    int i;
    int content_start_index = 2; // Where file content starts in argv
    int content_was_written = 0; // Flag to track if any content was written

    // Check for minimum arguments: filename must be provided
    if (argc < 2 || strcmp(argv[1],"?") == 0) {
        printf("Usage: touch <filename> [optional content]\n");
        exit(1);
    }

    // Determine the required file flags based on whether content is provided.
    // If argc == 2, no content is provided (basic touch).
    // If argc > 2, content is provided (create/overwrite and write).
    int flags;

    if (argc == 2) {
        // Basic 'touch' functionality: Create if it doesn't exist, but don't
        // truncate if it does. We use O_CREATE | O_WRONLY here to ensure it exists.
        flags = O_CREATE | O_WRONLY;
    } else {
        // Content provided: Create if necessary, and TRUNCATE if it exists
        // (to clear old content before writing new).
        flags = O_CREATE | O_WRONLY | O_TRUNC;
    }

    // Open/Create the file
    // Note: If the file exists and flags includes O_TRUNC, the file is cleared.
    fd = open(argv[1], flags);

    if (fd < 0) {
        printf("touch: cannot open or create file '%s'\n", argv[1]);
        exit(1);
    }

    // If content was provided, write it to the file.
    if (argc > content_start_index) {
        for (i = content_start_index; i < argc; i++) {
            char *word = argv[i];
            content_was_written = 1; // Mark that content is being written

            // Write the current word
            if (write(fd, word, strlen(word)) != strlen(word)) {
                printf("touch: failed to write word '%s'\n", word);
                close(fd);
                exit(1);
            }

            // Write a space after every word except the last one
            if (i < argc - 1) {
                if (write(fd, " ", 1) != 1) {
                    printf("touch: failed to write space\n");
                    close(fd);
                    exit(1);
                }
            }
        }

        // *** ADD THE NEWLINE CHARACTER HERE ***
        // Only write the newline if we actually wrote some content words.
        if (content_was_written) {
            if (write(fd, "\n", 1) != 1) {
                printf("touch: failed to write newline\n");
                close(fd);
                exit(1);
            }
        }
    }

    // Close the file descriptor
    close(fd);
    exit(0);
}
