#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define USERNAME "dat_wil"
#define PASSWORD "admin"
#define USERNAME_LENGTH (sizeof(USERNAME) - 1)
#define PASSWORD_LENGTH (sizeof(PASSWORD) - 1)

#define USERNAME_BUFFER_SIZE 256
#define PASSWORD_BUFFER_SIZE 64

#define PASSWORD_READ_SIZE 100
#define USERNAME_READ_SIZE 0x100

#define LOGIN_BANNER "********* ADMIN LOGIN PROMPT *********"
#define USERNAME_PROMPT "Enter Username: "
#define PASSWORD_PROMPT "Enter Password: "
#define VERIFY_MESSAGE "verifying username....\n"
#define FAIL_MESSAGE_USERNAME "nope, incorrect username...\n"
#define FAIL_MESSAGE_PASSWORD "nope, incorrect password...\n"

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

char a_user_name[USERNAME_BUFFER_SIZE] = {0};

static int verify_user_name(const char *username)
{
    return strncmp(username, USERNAME, USERNAME_LENGTH) == 0;
}

static int verify_user_pass(const char *password)
{
    return strncmp(password, PASSWORD, PASSWORD_LENGTH) == 0;
}

int main(void)
{
    char password[PASSWORD_BUFFER_SIZE] = {0};
    int ret = EXIT_SUCCESS;

    puts(LOGIN_BANNER);
    printf(USERNAME_PROMPT);
    fgets(a_user_name, USERNAME_READ_SIZE, stdin);

    puts(VERIFY_MESSAGE);
    if (!verify_user_name(a_user_name)) {
        puts(FAIL_MESSAGE_USERNAME);
        ret = EXIT_FAILURE;
    }

    puts(PASSWORD_PROMPT);
    fgets(password, PASSWORD_READ_SIZE, stdin);

    if (!verify_user_pass(password)) {
        puts(FAIL_MESSAGE_PASSWORD);
        ret = EXIT_FAILURE;
    }

    return ret;
}
