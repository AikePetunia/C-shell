#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "command.h"
#include "execute.h"
#include "parser.h"
#include "parsing.h"
#include "builtin.h"

static void show_prompt(void) {
    printf ("mybash> ");
    fflush (stdout);
}

int main(int argc, char *argv[]) {
    pipeline pipe;
    Parser input;
    bool quit = false;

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

