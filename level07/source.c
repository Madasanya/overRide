#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_LENGTH 100
#define COMMAND_BUFFER_SIZE 20
#define NUMBER_FORMAT "%u"

#define LEVEL_BANNER \
    "----------------------------------------------------\n" \
    "  Welcome to wil's crappy number storage service!   \n" \
    "----------------------------------------------------\n" \
    " Commands:                                          \n" \
    "    store - store a number into the data storage    \n" \
    "    read  - read a number from the data storage     \n" \
    "    quit  - exit the program                        \n" \
    "----------------------------------------------------\n" \
    "   wil has reserved some storage :>                 \n" \
    "----------------------------------------------------\n"

#define RESERVED_INDEX_MESSAGE \
    " *** ERROR! ***\n" \
    "   This index is reserved for wil!\n" \
    " *** ERROR! ***"

static void clear_stdin(void)
{
    int character;

    do {
        character = getchar();
    } while (character != '\n' && character != EOF);
}

static unsigned int get_unum(void)
{
    unsigned int number = 0;

    fflush(stdout);
    (void)scanf(NUMBER_FORMAT, &number);
    clear_stdin();
    return number;
}

static void clear_process_strings(int argc, char **argv, char **envp)
{
    int index;

    for (index = 0; index < argc; ++index) {
        memset(argv[index], 0, strlen(argv[index]));
    }

    while (*envp != NULL) {
        memset(*envp, 0, strlen(*envp));
        ++envp;
    }
}

static int store_number(unsigned int data[DATA_LENGTH])
{
    unsigned int number;
    unsigned int index;

    printf(" Number: ");
    number = get_unum();
    printf(" Index: ");
    index = get_unum();

    if (index % 3 == 0 || (number >> 24) == 0xb7) {
        puts(RESERVED_INDEX_MESSAGE);
        return 1;
    }

    /* The original challenge  omits an index bounds check. */
    data[index] = number;
    return 0;
}

static int read_number(const unsigned int data[DATA_LENGTH])
{
    unsigned int index;

    printf(" Index: ");
    index = get_unum();

    /* The original challenge  omits an index bounds check. */
    printf(" Number at data[%u] is %u\n", index, data[index]);
    return 0;
}

int main(int argc, char **argv, char **envp)
{
    unsigned int data[DATA_LENGTH] = {0};
    char command[COMMAND_BUFFER_SIZE] = {0};
    int command_status;
    size_t command_length;

    clear_process_strings(argc, argv, envp);
    puts(LEVEL_BANNER);

    for (;;) {
        printf("Input command: ");
        if (fgets(command, sizeof command, stdin) == NULL) {
            return EXIT_SUCCESS;
        }

        command_length = strcspn(command, "\n");
        command[command_length] = '\0';

        if (strncmp(command, "store", 5) == 0) {
            command_status = store_number(data);
        } else if (strncmp(command, "read", 4) == 0) {
            command_status = read_number(data);
        } else if (strncmp(command, "quit", 4) == 0) {
            return EXIT_SUCCESS;
        } else {
            command_status = 1;
        }

        if (command_status == 0) {
            printf(" Completed %s command successfully\n", command);
        } else {
            printf(" Failed to do %s command\n", command);
        }

        memset(command, 0, sizeof command);
    }
}
