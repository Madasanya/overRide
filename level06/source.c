#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ptrace.h>

#define LOGIN_BUFFER_SIZE 32
#define LOGIN_MINIMUM_LENGTH 6
#define SERIAL_FORMAT "%u"
#define AUTH_SUCCESS 0
#define AUTH_FAILURE 1
#define CONTROL_CHARACTER_MINIMUM ' '
#define XOR_MASK 0x1337
#define INITIAL_HASH 0x5eeded
#define HASH_MODULUS 0x539

#define LEVEL06_BANNER "***********************************\n" \
                       "*\t\tlevel06\t\t  *\n" \
                       "***********************************"
#define LOGIN_PROMPT "-> Enter Login: "
#define ACCOUNT_PROMPT "***********************************\n" \
                       "***** NEW ACCOUNT DETECTED ********\n" \
                       "***********************************"
#define SERIAL_PROMPT "-> Enter Serial: "
#define AUTHENTICATED_MESSAGE "Authenticated!"
#define SHELL_COMMAND "/bin/sh"
#define TAMPER_MESSAGES "\x1b[32m.---------------------------.\n" \
                        "\x1b[31m| !! TAMPERING DETECTED !!  |\n" \
                        "\x1b[32m'---------------------------'"

int auth(char *login, unsigned int serial)
{
    size_t login_length;
    unsigned int hash;
    int index;

    login_length = strcspn(login, "\n");
    login[login_length] = '\0';
    login_length = strnlen(login, LOGIN_BUFFER_SIZE);

    if ((int)login_length < LOGIN_MINIMUM_LENGTH) {
        return AUTH_FAILURE;
    }

    if (ptrace(PTRACE_TRACEME, 0, 0, 0) == -1) {
        puts(TAMPER_MESSAGES);
        return AUTH_FAILURE;
    }

    hash = ((unsigned int)login[3] ^ XOR_MASK) + INITIAL_HASH;
    for (index = 0; index < (int)login_length; ++index) {
        if (login[index] < CONTROL_CHARACTER_MINIMUM) {
            return AUTH_FAILURE;
        }
        hash = hash + ((unsigned int)login[index] ^ hash) % HASH_MODULUS;
    }

    if (serial == hash) {
        return AUTH_SUCCESS;
    }

    return AUTH_FAILURE;
}

int main(void)
{
    char login[LOGIN_BUFFER_SIZE] = {0};
    unsigned int serial;
    int auth_result;

    puts(LEVEL06_BANNER);
    printf(LOGIN_PROMPT);
    fgets(login, sizeof login, stdin);
    puts(ACCOUNT_PROMPT);
    printf(SERIAL_PROMPT);
    scanf(SERIAL_FORMAT, &serial);

    auth_result = auth(login, serial);
    if (auth_result == AUTH_SUCCESS) {
        puts(AUTHENTICATED_MESSAGE);
        system(SHELL_COMMAND);
    }

    return auth_result != AUTH_SUCCESS;
}

