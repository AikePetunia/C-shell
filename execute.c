#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "execute.h"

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
    // invocar las syscalls fork(); execvp() necesarias para
 // ejecutar los comandos en un entorno aislado del intérprete de línea de comandos.
};