#include "cell.h"


int main(int arg_counter, char **arg_vectors) {

    (void)arg_counter;
    int status;

    // child process
    if (fork() == 0)
        execvp(arg_vectors[1], arg_vectors + 1);

    wait(&status);

    printf("HelloWorld");
    return EXIT_SUCCESS;
}
