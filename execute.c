#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "execute.h"
#include "builtin.h"
#include <string.h>

// librerias de sistema 
#include <fcntl.h>          // file control (Para > y <),
#include <unistd.h>         // unix standard, para fork(), execpv(), pipe(), close()
#include <sys/types.h>      // datos basicos del sistema para compatibilidad en distinto hardware. Incluye pid()
#include <sys/wait.h>       // funciones de sincronismo tipo wait() await()

#ifdef REPLACE_SYSCALLS
#include "tests/syscall_mock.h"
#endif

static char **cmd_to_args(scommand cmd);

/** 
 *  @brief Recupera argumentos del scommand
 * 
 *  Recibe un comando basico y guarda en un arreglo cada uno de sus argumentos, quedando:
 * [comando, [args...]]
 * 
*/
char **cmd_to_args(scommand cmd){
    assert(cmd != NULL);
    int tam = scommand_length(cmd);   
    char **args = malloc((tam + 1)*sizeof(char *));
    for(int i = 0; i < tam; i++){
        args[i] = strdup(scommand_front(cmd));
        scommand_pop_front(cmd);
    }
    args[tam] = NULL;
    return args;
}

/**
 * @brief Ejecuta un pipeline, identificando comandos internos, forkeando y redirigiendo entrada/salida
 * 
 * si hay más de un comando, se crean la cantidad de pipes necesarias 
 *
 * @param apipe - modificable en el proceso de ejecución
 * Requires: apipe!=NULL
 */
void execute_pipeline(pipeline apipe) {
    assert(apipe != NULL);

    if (builtin_alone(apipe)) {
        builtin_run(pipeline_front(apipe));
        return;
    }

    bool must_wait = pipeline_get_wait(apipe);

    int tam = pipeline_length(apipe);
    int cant_pipes = 0;
    int (*file_descriptor)[2] = NULL;

    if(tam > 1){ 
        cant_pipes = tam - 1;
        file_descriptor = malloc(cant_pipes * sizeof(int[2]));

        if(file_descriptor == NULL){  
            perror("Error en creacion de file_descriptor");
            exit(EXIT_FAILURE);
        }
    }
    
    // crea, reserva y valida los pipes en un buffer de memoria en el sistema operativo
    // sirve para pedirle al kernel que el file_descriptor debe devolver un fd de lectura y otro de escritura
    for (int i = 0; i < cant_pipes; i++) {  
        // crea pipes en la posicion i. Puede llamar si se llego al limite de desciptores por proceso
        // limite global del siste,am falta de memoria o direccion de memoria invalida, retornando -1 en caso de error
        if(pipe(file_descriptor[i]) == -1){  
            perror("Error en la creacion de pipes");
            exit(EXIT_FAILURE);
        }
    }

    /*
     * Por cada stdout que hay de un comando, lo guardo, y lo convierto en el 
     * stdin del siguiente comando, comunicando así la los output->input->output
     */
    for(int i = 0; i < tam; i++){
        pid_t pid = fork();
        // Manejo errores en el uso de forks
        if (pid < 0) {  
            perror("Error en la creacion de fork");
            exit(EXIT_FAILURE);
        }
        
        if (pid == 0){ // Solo el hijo va realizar la funcion
            scommand cmd = pipeline_front(apipe); // Obtengo comando a realizar de la pipeline
            
            // ********
            // manejo de < y > en pipes, sea archivo o no.
            // ********
            
            // MANEJO DE ENTRADAS (STDIN) 
            // Si el comando especifica un archivo de entrada (<), se abre en modo lectura (O_RDONLY)
            // y se redirige el STDIN del proceso hacia él. en el otro caso, si no es el primer 
            // comando del pipeline (i > 0), se conecta el STDIN al extremo de lectura del pipe anterior.
            if(scommand_get_redir_in(cmd) != NULL){ 
                int entrada = open(scommand_get_redir_in(cmd), O_RDONLY, 0);
                if(entrada == -1) {
                    perror("Error al abrir archivo de entrada");
                    exit(EXIT_FAILURE);
                }
                dup2(entrada, STDIN_FILENO);
                close(entrada); // Cierra el descriptor original tras duplicarlo
            } else if(i > 0){
                if(dup2(file_descriptor[i - 1][0], STDIN_FILENO) == -1){ 
                    perror("Error duplicando el descriptor de archivo en STDIN");
                    exit(EXIT_FAILURE);
                }
            }

            // --- MANEJO DE SALIDAS (STDOUT) ---
            // si es el último comando del pipeline y hay un archivo de salida especificado (>), 
            // se abre (o crea) el archivo y se redirige el STDOUT hacia él. Si no es el último 
            // comando (i < cant_pipes), se redirige el STDOUT al extremo de escritura del pipe actual 
            // para que el siguiente proceso lo reciba como entrada.
            if(scommand_get_redir_out(cmd) != NULL && i == cant_pipes){ 
                int salida = open(scommand_get_redir_out(cmd), O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if(salida == -1) {
                    perror("Error al abrir archivo de salida");
                    exit(EXIT_FAILURE);
                }
                dup2(salida, STDOUT_FILENO);
                close(salida); // Cierra el descriptor original tras duplicarlo
            } else if(i < cant_pipes){
                if(dup2(file_descriptor[i][1], STDOUT_FILENO) == -1){ 
                    perror("Error en dup2 STDOUT");
                    exit(EXIT_FAILURE);
                }
            }
            
            // cierra todos los fdescriptores de los pipes en el proceso hijo
            for (int j = 0; j < cant_pipes; j++) {
                close(file_descriptor[j][0]);
                close(file_descriptor[j][1]);
            }

            // Ejecuta los comandos internos si es que hay uno en el pipe.
            if(builtin_is_internal(cmd)){
                builtin_run(cmd);
                exit(EXIT_SUCCESS);
            } else {
                char **args = cmd_to_args(cmd);       // Obtengo los argumentos del comando
                execvp(args[0], args); // Ejecuta el comando

                // Solo llega aca si execvp(...) fallo
                perror("Error en la ejecucion de execvp()");
                exit(EXIT_FAILURE);
            }
        }
        pipeline_pop_front(apipe); // Elimino comando ya realizado de la pipeline
    }

    // cierra todos los fdescriptores de los pipes en el proceso padre
    for (int j = 0; j < cant_pipes; j++) {
        close(file_descriptor[j][0]);
        close(file_descriptor[j][1]);
    }

    // Sincroniza la finalizacion de todos los hijos
    if (must_wait) {
        for (int i = 0; i < tam; i++) {
            wait(NULL);
        }
    }

    free(file_descriptor);
}
