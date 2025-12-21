#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

// The default number of lines to display.
#define DEFAULT_LINES 10
// Maximum size for a single line buffer, a reasonable size for xv6 user programs.
#define MAX_LINE_LEN 512
// Maximum number of lines we can store in the circular buffer.
#define MAX_BUFFER_LINES 1024

// Circular buffer setup:
char line_storage[MAX_BUFFER_LINES * MAX_LINE_LEN];
char *line_pointers[MAX_BUFFER_LINES];

void
tail(int fd, int nlines)
{
    int i;
    int total_lines = 0;
    int current_line_idx = 0; // Index for the current slot being written
    int line_char_idx = 0;    // Index for the character position within the current slot
    char buf[MAX_LINE_LEN];
    int n, j;

    // Initialize line pointers to point to the beginning of each slot
    for (i = 0; i < MAX_BUFFER_LINES; i++) {
        line_pointers[i] = line_storage + (i * MAX_LINE_LEN);
    }

    // --- Reading and Buffering Phase ---
    while ((n = read(fd, buf, sizeof(buf))) > 0) {
        for (i = 0; i < n; i++) {

            // Write the character into the current slot
            line_pointers[current_line_idx][line_char_idx] = buf[i];
            line_char_idx++;

            // Check for line truncation (line is too long)
            if (line_char_idx == MAX_LINE_LEN) {
                // Truncate the line and move to the next slot
                line_pointers[current_line_idx][MAX_LINE_LEN - 1] = '\0';

                // Move to the next line slot, wrapping around MAX_BUFFER_LINES
                current_line_idx = (current_line_idx + 1) % MAX_BUFFER_LINES;
                line_char_idx = 0;
                total_lines++;
            }

            // Check for newline character (end of a valid line)
            if (buf[i] == '\n') {
                // Null-terminate the line (replacing '\n')
                line_pointers[current_line_idx][line_char_idx - 1] = '\0';

                // Move to the next line slot, wrapping around MAX_BUFFER_LINES
                current_line_idx = (current_line_idx + 1) % MAX_BUFFER_LINES;
                line_char_idx = 0;
                total_lines++;
            }
        }
    }

    if (n < 0) {
        fprintf(2, "tail: read error\n");
        return;
    }

    // --- Output Phase ---
    int lines_to_print;
    int start_index;

    if (total_lines == 0) {
        return;
    }

    if (total_lines < nlines) {
        // Not enough lines read, print all of them, starting from index 0.
        lines_to_print = total_lines;
        start_index = 0;
    } else {
        // Print exactly nlines lines.
        lines_to_print = nlines;

        // Calculate the start index using wrapping subtraction
        start_index = (current_line_idx - lines_to_print + MAX_BUFFER_LINES) % MAX_BUFFER_LINES;
    }

    // Iterate and print the determined number of lines
    for (j = 0; j < lines_to_print; j++) {
        int idx = (start_index + j) % MAX_BUFFER_LINES;

        if (line_pointers[idx] && strlen(line_pointers[idx]) > 0) {
            write(1, line_pointers[idx], strlen(line_pointers[idx]));
            write(1, "\n", 1);
        }
    }
}

int
main(int argc, char *argv[])
{
    int fd, i;
    int nlines = DEFAULT_LINES;
    char *filename = 0;

    // The variable 'has_n_flag' was removed here to fix the compiler error.

    // --- 1. Handle No Arguments or Help Request ('?') ---
    if (argc == 1 || strcmp(argv[1], "?") == 0 || argc < 2) {
        fprintf(2, "Usage: tail [-n N] [file]\nDisplays the last N lines of a file or standard input.\n");
        exit(0);

    }

    // --- 2. Parse Arguments ---
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-n") == 0) {
            // Found '-n' flag
            if (++i >= argc) {
                fprintf(2, "Usage: tail [-n N] [file]\n");
                exit(1);
            }
            nlines = atoi(argv[i]);
            if (nlines <= 0 || nlines > MAX_BUFFER_LINES) {
                fprintf(2, "tail: line count must be between 1 and %d\n", MAX_BUFFER_LINES);
                exit(1);
            }
        } else {
            // Assume the argument is the filename
            filename = argv[i];

            // Stop parsing flags if a filename is foun
            break;
        }
    }

    // --- 3. Open File or Use Standard Input ---
    if (filename == 0) {
        // No filename provided, use standard input (fd 0)
        tail(0, nlines);
    } else {
        // Filename provided
        if ((fd = open(filename, O_RDONLY)) < 0) {
            fprintf(2, "tail: cannot open %s\n", filename);
            exit(1);
        }
        tail(fd, nlines);
        close(fd);
    }

    exit(0);
}
