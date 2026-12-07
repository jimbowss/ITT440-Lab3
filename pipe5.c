#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>

void sigint_handler(int sig) {
    const char msg[] = "\nSIGINT signal received!\n";
    write(STDOUT_FILENO, msg, sizeof(msg) - 1);
}

int isPrime(int number) {
    if(number < 2) {
        return 0;
    }

    for(int i = 2; i <= number / i; i++) {
        if(number % i == 0) {
            return 0;
        }
    }

    return 1;
}

int main(void) {
    int pipefds[2];
    int number;

    if(signal(SIGINT, sigint_handler) == SIG_ERR) {
        perror("signal");
        exit(EXIT_FAILURE);
    }

    if(pipe(pipefds) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();

    if(pid == 0) {
        close(pipefds[0]);

        printf("Child process: Enter a number: ");
        fflush(stdout);

        if(scanf("%d", &number) != 1) {
            printf("Invalid input.\n");
            exit(EXIT_FAILURE);
        }

        write(pipefds[1], &number, sizeof(number));
        close(pipefds[1]);

        exit(EXIT_SUCCESS);
    }
    else if(pid > 0) {
        close(pipefds[1]);

        ssize_t bytes = read(pipefds[0], &number, sizeof(number));
        close(pipefds[0]);

        wait(NULL);

        if(bytes != sizeof(number)) {
            printf("No valid number received.\n");
            return EXIT_FAILURE;
        }

        printf("Parent process received: %d\n", number);

        if(isPrime(number)) {
            printf("%d is a prime number.\n", number);
        }
        else {
            printf("%d is not a prime number.\n", number);
        }
    }
    else {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}
