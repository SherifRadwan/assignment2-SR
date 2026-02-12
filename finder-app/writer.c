#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    // 1. Setup syslog logging using LOG_USER facility
    openlog("writer-app", LOG_PID, LOG_USER);

    // 2. Validate arguments: Expecting [writefile] and [writestr]
    if (argc != 3) {
        syslog(LOG_ERR, "Invalid number of arguments. Expected 2, got %d", argc - 1);
        fprintf(stderr, "Usage: %s <file> <string>\n", argv[0]);
        closelog();
        return 1;
    }

    const char *writefile = argv[1];
    const char *writestr = argv[2];

    // 3. Open the file for writing
    // O_WRONLY: Write only
    // O_CREAT: Create if doesn't exist
    // O_TRUNC: Overwrite existing content
    // 0644: Permissions (rw-r--r--)
    int fd = open(writefile, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd == -1) {
        syslog(LOG_ERR, "Error opening file %s: %s", writefile, strerror(errno));
        perror("Error opening file");
        closelog();
        return 1;
    }

    // 4. Log the attempt at LOG_DEBUG level
    syslog(LOG_DEBUG, "Writing %s to %s", writestr, writefile);

    // 5. Write the string to the file
    ssize_t nr = write(fd, writestr, strlen(writestr));
    if (nr == -1) {
        syslog(LOG_ERR, "Error writing to file: %s", strerror(errno));
        perror("Error writing to file");
        close(fd);
        closelog();
        return 1;
    } else if (nr != strlen(writestr)) {
        syslog(LOG_ERR, "Partial write occurred to %s", writefile);
    }

    // 6. Cleanup
    close(fd);
    closelog();

    return 0;
}