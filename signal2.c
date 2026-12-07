#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <signal.h>
#include <unistd.h>

void signal_handler(int sig)
{
    if (sig == SIGINT)
        write(1, "This is a special signal handler for SIGINT\n", 44);

    else if (sig == SIGTSTP)
        write(1, "This is a special signal handler for SIGTSTP\n", 45);

    else if (sig == SIGQUIT)
        write(1, "This is a special signal handler for SIGQUIT\n", 45);
}

int main(void)
{
    char s[200];

    if (signal(SIGINT, signal_handler) == SIG_ERR){
        perror("signal");
        exit(1);
    }

    if (signal(SIGTSTP, signal_handler) == SIG_ERR){
        perror("signal");
        exit(1);
    }

    if (signal(SIGQUIT, signal_handler) == SIG_ERR){
        perror("signal");
        exit(1);
    }

    printf("Enter a string:\n");

    if (fgets(s, 200, stdin) == NULL)
        perror("gets");
    else
        printf("you entered: %s\n", s);

    return 0;
}
