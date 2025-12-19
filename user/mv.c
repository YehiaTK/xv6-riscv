#include "kernel/types.h"
#include "kernel/stat.h" // Required for the struct stat and stat() function
#include "user/user.h"
#include "kernel/fcntl.h"

// Note: This implementation uses link/unlink and explicitly rejects directories.
// It is the most robust way to implement mv without the rename() system cal

int
main(int argc, char *argv[])
{
    // Check for correct number of arguments: must be 3 (mv, source, destination)
    if (argc != 3 || strcmp(argv[1],"?")==0) {
        fprintf(2, "Usage: mv <source> <destination>\n");
        exit(1);
    }

    char *source_path = argv[1];
    char *dest_path = argv[2];
    struct stat st;

    // 1. Check if source exists and get its metadata (to find its type)
    if (stat(source_path, &st) < 0) {
        fprintf(2, "mv: cannot access '%s': No such file or directory\n", source_path);
        exit(1);
    }

    // 2. Reject Directories: link/unlink cannot move directories (like 'ts').
    if (st.type == T_DIR) {
        fprintf(2, "mv: cannot move '%s': Is a directory\n", source_path);
        fprintf(2, "HINT: Directory movement requires the kernel 'rename' system call.\n");
        exit(1);
    }

    // 3. Perform the move for a regular file (T_FILE like 'tss')
    // Link: Creates a new directory entry (dest_path) pointing to the old file's data.
    if (link(source_path, dest_path) < 0) {
        // This will fail if the destination is an existing directory.
        fprintf(2, "mv: link %s to %s failed\n", source_path, dest_path);
        exit(1);
    }

    // 4. Unlink: Removes the original directory entry (source_path).
    // The file content remains because the new link (dest_path) holds a reference.
    if (unlink(source_path) < 0) {
        // Warning: The move succeeded, but the old name wasn't removed.
        fprintf(2, "mv: WARNING: unlink %s failed. File now has two names.\n", source_path);
        // We still exit(0) because the file is successfully moved to the destination.
        exit(0);
    }

    // Success for T_FILE
    exit(0);
}
