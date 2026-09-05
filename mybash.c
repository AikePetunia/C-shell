#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "command.h"
#include "execute.h"
#include "parser.h"
#include "parsing.h"
#include "builtin.h"
#include <string.h>
#include <signal.h>
#include <sys/wait.h>

sig_atomic_t child_exit_status;

static void clean_up_child_process (int signal_number) {
    /* Clean up the child process. */
    int status;
    wait (&status);
    /* Store its exit status in a global variable. */
    child_exit_status = status;
}

static void show_prompt(void) {
    printf ("mybash> ");
    fflush (stdout);
}

int main(int argc, char *argv[]) {
    pipeline pipe;
    Parser input;
    bool quit = false;
    struct sigaction sigchld_action;

    /* Handle SIGCHLD by calling clean_up_child_process. */
    memset (&sigchld_action, 0, sizeof (sigchld_action));
    sigchld_action.sa_handler = &clean_up_child_process;
    sigchld_action.sa_flags = SA_RESTART;
    sigaction (SIGCHLD, &sigchld_action, NULL);

    input = parser_new(stdin);
    while (!quit) {
        // Mostramos el prompt
        show_prompt();
        // Crear una instancia del parser con la entrada estándar (stdin).
        pipe = parse_pipeline(input);
        // Si el pipeline resultante no es NULL, pasárselo al módulo execute para su ejecución.
        if (pipe != NULL) {
            execute_pipeline(pipe);
            pipeline_destroy(pipe);
        }
        quit = parser_at_eof(input);
    }
    parser_destroy(input); input = NULL;
    return EXIT_SUCCESS;
}

