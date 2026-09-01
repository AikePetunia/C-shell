#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "execute.h"
#include "builtin.h"
#include <string.h>

#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

static char **cmd_to_args(scommand cmd);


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
        args[i] = strdup(scommand_front(cmd));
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
    int cant_pipes = 0;
    int (*fd)[2] = NULL;

    if(tam > 1){ // Si hay mas de un comando creo las pipes necesarias
        cant_pipes = tam - 1;
        fd = malloc(cant_pipes * sizeof(int[2])); // Reservo memoria para todos los pipes a usar
        if(fd == NULL){  // Manejo errores en la creacion de fd
            perror("Error en creacion de fd");
            exit(EXIT_FAILURE);
        }
    }
    
    for (int i = 0; i < cant_pipes; i++) {  // Manejo errores en la creacion de los pipes
        if(pipe(fd[i]) == -1){  // pipe(...) permite crear un pipe en la posicion i y retorna -1 en caso de error
            perror("Error en la creacion de pipes");
            exit(EXIT_FAILURE);
        }
    }

    for(int i = 0; i < tam; i++){
        pid_t pid = fork();
        if(pid < 0){  // Manejo errores en el uso de forks
            perror("Error en la creacion de fork");
            exit(EXIT_FAILURE);
        }
        
        if (pid == 0){ // Solo el hijo va realizar la funcion
            scommand cmd = pipeline_front(apipe); // Obtengo comando a realizar de la pipeline
            
            if(scommand_get_redir_in(cmd) != NULL){ // Si al ejecutar comando existe direccion de entrada redirijo la entrada estandar a ese archivo
                int entrada = open(scommand_get_redir_in(cmd), O_RDONLY);
                dup2(entrada, STDIN_FILENO);
            } else if(i > 0){
                if(dup2(fd[i - 1][0], STDIN_FILENO) == -1){ // Seteo la entrada estandar en la lectura del pipe anterior | Si retorna -1 hubo error
                    perror("Error en dup2 STDIN");
                    exit(EXIT_FAILURE);
                }
            }

            if(scommand_get_redir_out(cmd) != NULL && i == cant_pipes){ // Si estoy en el ultimo comando y existe direccion de salida redirijo la salida estandar a ese archivo
                int salida = open(scommand_get_redir_out(cmd), O_WRONLY);
                dup2(salida, STDOUT_FILENO);
            } else if(i < tam - 1){
                if(dup2(fd[i][1], STDOUT_FILENO) == -1){ // Seteo la salida estandar en la escritura del pipe actual | Si retorna -1 hubo error
                    perror("Error en dup2 STDOUT");
                    exit(EXIT_FAILURE);
                }
            }
            
            // Cerramos todos los pipes
            for (int j = 0; j < cant_pipes; j++) {
                close(fd[j][0]);
                close(fd[j][1]);
            }

            if(builtin_is_internal(cmd)){
                builtin_run(cmd);
                exit(1);
            }
            else{
                char **args = cmd_to_args(cmd);       // Obtengo los argumentos del comando
                execvp(args[0], args); // Ejecuta el comando
                // Solo llega aca si execvp(...) falla
                perror("Error en la ejecucion de execvp()");
                exit(EXIT_FAILURE);
            }
        }
        pipeline_pop_front(apipe); // Elimino comando ya realizado de la pipeline
    }

    // Cerramos todos los pipes
    for (int j = 0; j < cant_pipes; j++) {
        close(fd[j][0]);
        close(fd[j][1]);
    }

    // Hace que el padre espere la finalizacion de todos los hijos
    for(int i = 0; i < tam; i++){
        wait(NULL);
    }

    free(fd);
    pipeline_destroy(apipe);
}
// invocar las syscalls fork(); execvp() necesarias para
// ejecutar los comandos en un entorno aislado del intérprete de línea de comandos.