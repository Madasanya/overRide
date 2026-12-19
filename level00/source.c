#include <stdio.h>
#include <stdlib.h>

#define BANNER_LINE "***********************************"
#define BANNER_TEXT "* \t     -Level00 -\t\t  *"
#define PASSWORD_PROMPT "Password:"
#define PASSWORD_FORMAT "%d"
#define PASSWORD 0x149c
#define FAIL_MESSAGE "\nInvalid Password!"
#define PASS_MESSAGE "\nAuthenticated!"
#define SHELL_CMD "/bin/sh"

int main(void)
{
    int input_value;

    puts(BANNER_LINE);
    puts(BANNER_TEXT);
    puts(BANNER_LINE);
    printf(PASSWORD_PROMPT);
    scanf(PASSWORD_FORMAT, &input_value);

    if (input_value != PASSWORD) {
        puts(FAIL_MESSAGE);
    } else {
        puts(PASS_MESSAGE);
        system(SHELL_CMD);
    }

    return input_value != PASSWORD;
}
