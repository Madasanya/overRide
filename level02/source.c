#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PASSWORD_FILE "/home/users/level03/.pass"
#define PASSWORD_FILE_MODE "r"
#define PASSWORD_BUFFER_SIZE 48
#define PASSWORD_READ_SIZE 0x29
#define USERNAME_BUFFER_SIZE 100
#define INPUT_BUFFER_SIZE 100
#define STRING_TERMINATOR '\0'
#define SIZE_OF_BYTE 1
#define SUCCESS_STATUS 0

#define NEWLINE "\n"
#define PASSWORD_FILE_OPEN_ERROR "ERROR: failed to open password file\n"
#define PASSWORD_FILE_READ_ERROR "ERROR: failed to read password file\n"
#define FAIL_EXIT_STATUS 1

#define SECURE_SYSTEM_BANNER "===== [ Secure Access System v1.0 ] ====="
#define BANNER_TOP "/***************************************\\"
#define BANNER_TEXT "| You must login to access this system. |"
#define BANNER_BOTTOM "\\**************************************/"
#define LOGIN_SEPARATOR "*****************************************"
#define USERNAME_PROMPT "--[ Username: "
#define PASSWORD_PROMPT "--[ Password: "
#define ACCESS_DENIED_SUFFIX " does not have access!"
#define GREETING_FORMAT "Greetings, %s!\n"
#define SHELL_CMD "/bin/sh"

int main(void)
{
    char username[USERNAME_BUFFER_SIZE] = {0};
    char password[INPUT_BUFFER_SIZE] = {0};
    char stored_password[PASSWORD_BUFFER_SIZE] = {0};
    size_t password_length;
    size_t bytes_read;
    FILE *password_file;

    password_file = fopen(PASSWORD_FILE, PASSWORD_FILE_MODE);
    if (password_file == NULL) {
        fwrite(PASSWORD_FILE_OPEN_ERROR, SIZE_OF_BYTE, sizeof(PASSWORD_FILE_OPEN_ERROR) - 1, stderr);
        exit(FAIL_EXIT_STATUS);
    }

    bytes_read = fread(stored_password, SIZE_OF_BYTE, PASSWORD_READ_SIZE, password_file);
    password_length = strcspn(stored_password, NEWLINE);
    stored_password[password_length] = STRING_TERMINATOR;
    if (bytes_read != PASSWORD_READ_SIZE) {
        fwrite(PASSWORD_FILE_READ_ERROR, SIZE_OF_BYTE, sizeof(PASSWORD_FILE_READ_ERROR) - 1, stderr);
        fwrite(PASSWORD_FILE_READ_ERROR, SIZE_OF_BYTE, sizeof(PASSWORD_FILE_READ_ERROR) - 1, stderr);
        exit(FAIL_EXIT_STATUS);
    }

    fclose(password_file);

    puts(SECURE_SYSTEM_BANNER);
    puts(BANNER_TOP);
    puts(BANNER_TEXT);
    puts(BANNER_BOTTOM);
    printf(USERNAME_PROMPT);
    fgets(username, sizeof username, stdin);
    password_length = strcspn(username, NEWLINE);
    username[password_length] = STRING_TERMINATOR;

    printf(PASSWORD_PROMPT);
    fgets(password, sizeof password, stdin);
    password_length = strcspn(password, NEWLINE);
    password[password_length] = STRING_TERMINATOR;

    puts(LOGIN_SEPARATOR);
    if (strncmp(stored_password, password, PASSWORD_READ_SIZE) != 0) {
        printf(username);
        puts(ACCESS_DENIED_SUFFIX);
        exit(FAIL_EXIT_STATUS);
    }

    printf(GREETING_FORMAT, username);
    system(SHELL_CMD);

    return SUCCESS_STATUS;
}