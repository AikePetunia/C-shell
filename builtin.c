// módulo que implementa los comandos internos del intérprete de comandos.
#include "builtin.h"
#include <stdlib.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h> // para chdir()

static void handle_cd(scommand cmd);
static void handle_help(scommand cmd);
static void handle_exit(scommand cmd);

#ifdef REPLACE_SYSCALLS
#include "tests/syscall_mock.h"
#endif

struct internal_commands {
    const char *name; // nombre del comando
    void (*handler)(scommand); // funcion a ejecutar según nombre con parametro a pasar
};

/**
 * @brief Tabla de comandos internos
 * 
 * Para agregar un comando valido, basta con agregar su nombre y el nombre de su funcion
 */
static const struct internal_commands COMMANDS_TABLE[] = {
    {"cd", handle_cd},
    {"help", handle_help},
    {"exit", handle_exit},
    {NULL, NULL} // Terminador
};

/**
 * @brief Detecta si `cmd` es un comando interno
 *
 * @param cmd - Comando alojado en cmd
 *
 * @returns Bool si es interno el comando recibido
 * REQUIRES: cmd != NULL
 */
bool builtin_is_internal(scommand cmd) {
    assert(cmd != NULL);
    // por los TADS, no podemos acceder a la estructura interna de scommand aca ni en otro archivo,
    // por lo tanto se deben usar las funciones de command.h
    char *cmd_name = scommand_front(cmd); // ya ve si cmd es null o es vacio
    bool isInternal = false;

    assert(COMMANDS_TABLE[0].name != NULL); // debe haber comandos validos
    
    if (cmd_name != NULL) {
        int i = 0;
        // mientras no haya llegado al final y no encontramos un interno, seguimos iterando
        while(COMMANDS_TABLE[i].name != NULL && !isInternal) {
            if (strcmp(cmd_name, COMMANDS_TABLE[i].name) == 0) {
                isInternal =  true;
            } 
            i++;
        }
    }

    return isInternal;
}

/**
 * @brief verifica si un pipeline contiene sólo un comando el cual además es un comando interno
 * 
 * @param p - Comandos en pipe
 * 
 * @returns Bool si tiene comandos internos
 * 
 * REQUIRES: p != NULL
 * ENSURES: builtin_alone(p) == pipeline_length(p) == 1 &&
 *                     builtin_is_internal(pipeline_front(p))
 */
bool builtin_alone(pipeline p) {
    assert(p != NULL);
    return (pipeline_length(p) == 1) && builtin_is_internal(pipeline_front(p));
}

/**
 * @brief Ejecuta el comando interno
 * 
 * @param cmd - Comando dado
 * REQUIRES: builtin_is_internal(cmd)
 */
void builtin_run(scommand cmd) {
    assert(builtin_is_internal(cmd));

    char *cmd_name = scommand_front(cmd);
    bool executed_command = false;
    int i = 0;
    while (COMMANDS_TABLE[i].name != NULL && !executed_command) {
        // si el comando esta en la tablla de comandos internos, ejecuto la funcion correspondiente
        if (strcmp(cmd_name, COMMANDS_TABLE[i].name) == 0){
            COMMANDS_TABLE[i].handler(cmd);
            executed_command = true;
        }
        i++;
    }
}

/*************** LLAMADAS A FUNCIONES INTERNAS ***************/
/** 
 * @brief cierra el cmd, asegurandose de limpiar la memoria
 * 
 * @param cmd - comando recibido (exit)
 */

 // TODO: checkear si libera bien la memoria, no hay test para builtin solo asi que :l
void handle_exit(scommand cmd) {
    scommand_destroy(cmd);
    exit(EXIT_SUCCESS);
}

/**
 * @brief Cambia el directorio si el comadno es `cmd`
 * 
 * @param cmd - Comando recibido (cd)
 * 
 */
void handle_cd(scommand cmd) {
    // ej: si dan "cd /home", scommand_front es "cd", necesitamos "/home"
    scommand_pop_front(cmd); 
    
    // obtengo el path dado, si es cd " " (o sea, vacio), va a ~ (home)
    char *path = NULL;
    if (!scommand_is_empty(cmd)) {
        path = scommand_front(cmd);
    } else {
        path = getenv("HOME");
    }

    // cambia el directorio, y si da error imprime el error del syscall chdir
    if (path != NULL && chdir(path) != 0) {
        perror("cd"); 
    }
}

/**
 * @brief imprime el help de cmd
 * 
 * @param cmd - Comando recibido (help) // no creo que sea necesario q reciba un parametro
 * 
 */
 void handle_help(scommand cmd) {
     (void)cmd; // no warning de no uso de cmd. realmente no tiene uso, pero el parametro se pasa igual
     // re fachero, https://patorjk.com/software/taag/#p=display&f=Bloody&t=my+bash&x=none&v=4&h=4&w=80&we=false
     printf("\n");
     printf("     ███▄ ▄███▓▓██   ██▓    ▄▄▄▄    ▄▄▄        ██████  ██░ ██ \n");
     printf("    ▓██▒▀█▀ ██▒ ▒██  ██▒   ▓█████▄ ▒████▄    ▒██    ▒ ▓██░ ██▒\n");
     printf("    ▓██    ▓██░  ▒██ ██░   ▒██▒ ▄██▒██  ▀█▄  ░ ▓██▄   ▒██▀▀██░\n");
     printf("    ▒██    ▒██   ░ ▐██▓░   ▒██░█▀  ░██▄▄▄▄██   ▒   ██▒░▓█ ░██ \n");
     printf("    ▒██▒   ░██▒  ░ ██▒▓░   ░▓█  ▀█▓ ▓█   ▓██▒▒██████▒▒░▓█▒░██▓\n");
     printf("    ░ ▒░   ░  ░   ██▒▒▒    ░▒▓███▀▒ ▒▒   ▓▒█░▒ ▒▓▒ ▒ ░ ▒ ░░▒░▒\n");
     printf("    ░  ░      ░ ▓██ ░▒░    ▒░▒   ░   ▒   ▒▒ ░░ ░▒  ░ ░ ▒ ░▒░ ░\n");
     printf("    ░      ░    ▒ ▒ ░░      ░    ░   ░   ▒   ░  ░  ░   ░  ░░ ░\n");
     printf("           ░    ░ ░         ░            ░  ░      ░   ░  ░  ░\n");
     printf("                ░ ░              ░                            \n");
     printf("\n\n");

     printf("/*************************************************/\n");
     printf("Autores: \n");
     printf("Diego Valentino Honorato Bonetto\n");
     printf("Martin Alejandro Baez Suarez\n");
     printf("Facundo Rojas Salguero\n");
     printf("Eugenia Chico\n"); 
     printf("/************************************************/\n");

     printf("\n\n");

     printf("========= Comandos internos disponibles: =========\n");
     printf("  cd <path> : Cambia el directorio de trabajo.\n");
     printf("  help      : Muestra esta ayuda.\n");
     printf("  exit      : Sale del shell.\n");
     printf("=================================================\n");
 }
