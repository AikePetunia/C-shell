#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "execute.h"
#include "builtin.h"

#include <unistd.h>
#include <sys/types.h>


/** 
 *  @brief Recupera argumentos del scommand
 * 
 *  Recibe un comando basico y guarda en un arreglo cada uno de sus argumentos
 * 
*/
char **cmd_to_args(scommand cmd){
    assert(cmd != NULL);
    int tam = scommand_length(cmd);   // variable "tam" obligatoria, sin ella el largo del comando ira variando dentro del for
    char **args = malloc((tam + 1)*sizeof(char *));
    for(int i = 0; i < tam; i++){
        args[i] = scommand_front(cmd);
        scommand_pop_front(cmd);
    }
    args[tam] = NULL;
    return args;
}

/*
 * Ejecuta un pipeline, identificando comandos internos, forkeando, y
 *   redirigiendo la entrada y salida. puede modificar `apipe' en el proceso
 *   de ejecución.
 *   apipe: pipeline a ejecutar
 * Requires: apipe!=NULL
 */
/**
 * @brief Ejecuta un pipeline, identificando comandos internos, forkeando y redirigiendo entrada/salida
 * 
 * @param apipe - modificable en el proceso de ejecución
 * Requires: apipe!=NULL
 */
void execute_pipeline(pipeline apipe) {
    int tam = pipeline_length(apipe);

    int (*fd)[2] = malloc((tam - 1) * sizeof(int[2])); // Reservo memoria para todos los pipes a usar

    for (int i = 0; i < tam - 1; i++) {
        pipe(fd[i]);
    }

    for(int i = 0; i < tam; i++){
        pid_t pid = fork();
        
        if (pid == 0){ // Solo el hijo va realizar la funcion
            
            if(i > 0) dup2(fd[i - 1][0], STDIN_FILENO);
            if(i < tam - 1) dup2(fd[i][1], STDOUT_FILENO); // Seteo la entrada de datos

            // Cerramos todos los pipes
            for (int j = 0; j < tam - 1; j++) {
                close(fd[j][0]);
                close(fd[j][1]);
            }

            scommand cmd = pipeline_front(apipe); // Obtengo comando a realizar de la pipeline
            char **args = cmd_to_args(cmd);       // Obtengo los argumentos del comando

            execvp(args[0], args); // Ejecuta el comando
            exit(1);
        }
        pipeline_pop_front(apipe); // Elimino comando ya realizado de la pipeline
    }

    // Cerramos todos los pipes
    for (int j = 0; j < tam - 1; j++) {
        close(fd[j][0]);
        close(fd[j][1]);
    }

    // Hace que el padre espere la finalizacion de todos los hijos
    for(int i = 0; i < tam; i++){
        wait(NULL);
    }

    free(fd);
    pipeline_destroy(apipe);
    return 0;
};
// invocar las syscalls fork(); execvp() necesarias para
// ejecutar los comandos en un entorno aislado del intérprete de línea de comandos.