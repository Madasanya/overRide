#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ptrace.h>
#include <sys/prctl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define INPUT_BUFFER_SIZE 128
/* These ptrace values are specific to i386. */
#define ORIG_EAX_OFFSET 0x2c
#define EXECVE_SYSCALL_NUMBER 0xb

#define INPUT_PROMPT "Give me some shellcode, k"
#define CHILD_EXIT_MESSAGE "child is exiting..."
#define EXEC_DENIED_MESSAGE "no exec() for you"

int main(void)
{
    pid_t child_pid = fork();
    char input_buffer[INPUT_BUFFER_SIZE] = {0};
    int wait_status = 0;
    long traced_syscall_number = 0;

    if (child_pid == 0) {
        prctl(PR_SET_PDEATHSIG, SIGHUP);
        ptrace(PTRACE_TRACEME,
               0,
               0,
               0);
        puts(INPUT_PROMPT);
        gets(input_buffer);
    } else {
        do {
            wait(&wait_status);
            if (WIFEXITED(wait_status) || WIFSIGNALED(wait_status)) {
                puts(CHILD_EXIT_MESSAGE);
                return EXIT_SUCCESS;
            }

            traced_syscall_number = ptrace(PTRACE_PEEKUSER,
                                           child_pid,
                                           ORIG_EAX_OFFSET,
                                           0);
        } while (traced_syscall_number != EXECVE_SYSCALL_NUMBER);

        puts(EXEC_DENIED_MESSAGE);
        kill(child_pid, SIGKILL);
    }

    return EXIT_SUCCESS;
}
