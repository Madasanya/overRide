#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PASSWORD_LENGTH 0x11
#define RETURN_SUCCESS 0
#define RANDOM_SEED_ARG NULL
#define HARDCODED_PASSWORD 0x1337d00d

#define ENCODED_PASSWORD { \
    0x51, 0x7d, 0x7c, 0x75, 0x60, 0x73, 0x66, 0x67, \
    0x7e, 0x73, 0x66, 0x7b, 0x7d, 0x7c, 0x61, 0x33, \
    0x00 \
}

#define LEVEL03_BANNER "***********************************\n" \
                       "*\t\tlevel03\t\t**\n" \
                       "***********************************"
#define PASSWORD_PROMPT "Password:"
#define INVALID_PASSWORD_MESSAGE "\nInvalid Password"

#define INPUT_FORMAT "%d"

#define AUTHENTICATED_PASSWORD "Congratulations!"
#define SHELL_COMMAND "/bin/sh"

#define KEY_CASE_1 0x1
#define KEY_CASE_2 0x2
#define KEY_CASE_3 0x3
#define KEY_CASE_4 0x4
#define KEY_CASE_5 0x5
#define KEY_CASE_6 0x6
#define KEY_CASE_7 0x7
#define KEY_CASE_8 0x8
#define KEY_CASE_9 0x9
#define KEY_CASE_16 0x10
#define KEY_CASE_17 0x11
#define KEY_CASE_18 0x12
#define KEY_CASE_19 0x13
#define KEY_CASE_20 0x14
#define KEY_CASE_21 0x15

static int decrypt(unsigned int key)
{
    unsigned char decoded_password[PASSWORD_LENGTH] = ENCODED_PASSWORD;
    size_t index;
    int passwords_match = 1;
    int return_value;

    for (index = 0; index < PASSWORD_LENGTH - 1; ++index) {
        decoded_password[index] ^= (unsigned char)key;
    }

    for (index = 0; index < PASSWORD_LENGTH; ++index) {
        if (decoded_password[index] != (unsigned char)AUTHENTICATED_PASSWORD[index]) {
            passwords_match = 0;
            break;
        }
    }

    if (passwords_match) {
        return_value = system(SHELL_COMMAND);
    } else {
        return_value = puts(INVALID_PASSWORD_MESSAGE);
    }

    return return_value;
}

static void test(int first_value, int second_value)
{
    int key = second_value - first_value;

    switch (key) {
    case KEY_CASE_1:
    case KEY_CASE_2:
    case KEY_CASE_3:
    case KEY_CASE_4:
    case KEY_CASE_5:
    case KEY_CASE_6:
    case KEY_CASE_7:
    case KEY_CASE_8:
    case KEY_CASE_9:
    case KEY_CASE_16:
    case KEY_CASE_17:
    case KEY_CASE_18:
    case KEY_CASE_19:
    case KEY_CASE_20:
    case KEY_CASE_21:
        decrypt((unsigned int)key);
        break;
    default:
        decrypt((unsigned int)rand());
        break;
    }
}

int main(void)
{
    unsigned int random_seed = (unsigned int)time(RANDOM_SEED_ARG);
    int password;

    srand(random_seed);
    puts(LEVEL03_BANNER);
    printf(PASSWORD_PROMPT);
    scanf(INPUT_FORMAT, &password);
    test(password, HARDCODED_PASSWORD);
    return RETURN_SUCCESS;
}
