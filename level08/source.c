#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define LOG_BUFFER_SIZE 264
#define LOG_APPEND_LIMIT 254
#define BACKUP_PATH_BUFFER_SIZE 104
#define BACKUP_PATH_LENGTH_LIMIT 99

#define BACKUP_DIRECTORY "./backups/"
#define LOG_FILE_PATH "./backups/.log"
#define BACKUP_OPEN_FLAGS (O_WRONLY | O_CREAT | O_EXCL)
#define BACKUP_FILE_MODE 0660

#define FAILURE_STATUS 1
#define SUCCESS_STATUS 0

#define USAGE_FORMAT "Usage: %s filename\n"
#define ERROR_OPEN_FORMAT "ERROR: Failed to open %s\n"
#define ERROR_BACKUP_OPEN_FORMAT "ERROR: Failed to open %s%s\n"
#define LOG_START_PREFIX "Starting back up: "
#define LOG_FINISH_PREFIX "Finished back up "
#define LOG_LINE_FORMAT "LOG: %s\n"

static void log_wrapper(FILE *file, const char *prefix, const char *format)
{
    char log_message[LOG_BUFFER_SIZE];
    size_t prefix_length;
    size_t format_length;

    strcpy(log_message, prefix);
    prefix_length = strlen(log_message);
    format_length = strlen(log_message);
    snprintf(log_message + format_length,
             LOG_APPEND_LIMIT - prefix_length,
             format);
    log_message[strcspn(log_message, "\n")] = '\0';
    fprintf(file, LOG_LINE_FORMAT, log_message);
}

int main(int argc, char **argv)
{
    int backup_fd;
    int character_read;
    FILE *log_file;
    FILE *source_file;
    char backup_path[BACKUP_PATH_BUFFER_SIZE];
    char file_character;
    size_t backup_path_length;

    if (argc != 2) {
        printf(USAGE_FORMAT, argv[0]);
    }

    log_file = fopen(LOG_FILE_PATH, "w");
    if (log_file == NULL) {
        printf(ERROR_OPEN_FORMAT, LOG_FILE_PATH);
        exit(FAILURE_STATUS);
    }

    log_wrapper(log_file, LOG_START_PREFIX, argv[1]);
    source_file = fopen(argv[1], "r");
    if (source_file == NULL) {
        printf(ERROR_OPEN_FORMAT, argv[1]);
        exit(FAILURE_STATUS);
    }

    strcpy(backup_path, BACKUP_DIRECTORY);
    backup_path_length = strlen(backup_path);
    strncat(backup_path,
            argv[1],
            BACKUP_PATH_LENGTH_LIMIT - backup_path_length);
    backup_fd = open(backup_path, BACKUP_OPEN_FLAGS, BACKUP_FILE_MODE);
    if (backup_fd < 0) {
        printf(ERROR_BACKUP_OPEN_FORMAT, BACKUP_DIRECTORY, argv[1]);
        exit(FAILURE_STATUS);
    }

    for (;;) {
        character_read = fgetc(source_file);
        file_character = (char)character_read;
        if (file_character == EOF) {
            break;
        }
        write(backup_fd, &file_character, 1);
    }

    log_wrapper(log_file, LOG_FINISH_PREFIX, argv[1]);
    fclose(source_file);
    close(backup_fd);
    return SUCCESS_STATUS;
}
