#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BACKDOOR_INPUT_SIZE 128
#define MESSAGE_INPUT_SIZE 1024
#define USERNAME_INPUT_SIZE 128
#define USERNAME_STORAGE_SIZE 140
#define USERNAME_COPY_LIMIT 0x29
#define MESSAGE_STORAGE_SIZE 40
#define MESSAGE_LENGTH_OFFSET 0xb4
#define MESSAGE_LENGTH_INITIAL_VALUE 0x8c
#define MESSAGE_STATE_SIZE (USERNAME_STORAGE_SIZE + MESSAGE_STORAGE_SIZE + sizeof(int))
#define USERNAME_OFFSET USERNAME_STORAGE_SIZE
#define STRING_TERMINATOR '\0'
#define SUCCESS_STATUS 0

#define SET_MESSAGE_PROMPT ">: Msg @Unix-Dude"
#define SET_MESSAGE_INPUT_PROMPT ">>: "
#define SET_USERNAME_PROMPT ">: Enter your username"
#define SET_USERNAME_INPUT_PROMPT ">>: "
#define WELCOME_FORMAT ">: Welcome, %s"
#define MESSAGE_SENT_TEXT ">: Msg sent!"
#define BANNER "--------------------------------------------\n" \
                "|   ~Welcome to l33t-m$n ~    v1337        |\n" \
                "--------------------------------------------"

void secret_backdoor(void)
{
    char command[BACKDOOR_INPUT_SIZE];

    fgets(command, sizeof command, stdin);
    system(command);
}

static void set_msg(unsigned char *state)
{
    char message_input[MESSAGE_INPUT_SIZE] = {0};
    int message_length = *(int *)(state + MESSAGE_LENGTH_OFFSET);

    puts(SET_MESSAGE_PROMPT);
    printf(SET_MESSAGE_INPUT_PROMPT);
    fgets(message_input, sizeof message_input, stdin);
    strncpy((char *)state, message_input, (size_t)message_length);
}

static void set_username(unsigned char *state)
{
    char username_input[USERNAME_STORAGE_SIZE] = {0};
    int index;

    puts(SET_USERNAME_PROMPT);
    printf(SET_USERNAME_INPUT_PROMPT);
    fgets(username_input, USERNAME_INPUT_SIZE, stdin);
    for (index = 0;
         index < USERNAME_COPY_LIMIT && username_input[index] != STRING_TERMINATOR;
         ++index) {
        state[USERNAME_OFFSET + index] = (unsigned char)username_input[index];
    }
    printf(WELCOME_FORMAT, (char *)(state + USERNAME_OFFSET));
}

static void handle_msg(void)
{
    unsigned char state[MESSAGE_STATE_SIZE] = {0};
    int *message_length = (int *)(state + MESSAGE_LENGTH_OFFSET);

    *message_length = MESSAGE_LENGTH_INITIAL_VALUE;
    set_username(state);
    set_msg(state);
    puts(MESSAGE_SENT_TEXT);
}

int main(void)
{
    puts(BANNER);
    handle_msg();
    return SUCCESS_STATUS;
}
