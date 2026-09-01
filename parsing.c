#include <stdlib.h>
#include <stdbool.h>

#include "parsing.h"
#include "parser.h"
#include "command.h"
#include "assert.h"

/**
 * @brief Parsea un comando simple, identificando los argumentos y ejecutando lógica distinta
 * 
 * @param p - Comando a parsear
 */
static scommand parse_scommand(Parser p) {
    // crea el comando nuevo, separando el comando de los argumentos
    // el comando se verifica si es válido, y el parser_next_argument se encarga de valida y si corresponde algún secuenciacion
    scommand cmd = scommand_new(); 
    arg_kind_t arg; 
    char *comando = NULL ;
    comando = parser_next_argument(p, &arg); 
    parser_skip_blanks(p); 
   
    // identifica el tipo de argumento, y ejecuta una logica u otra dependiendo cual es. 
    // Iterando sobre todos los argumentos del comando
    while (comando != NULL) {
        if (arg == ARG_INPUT){
            scommand_set_redir_in(cmd, comando); 
        } else if (arg == ARG_NORMAL){
            scommand_push_back(cmd, comando); 
        } else if (arg == ARG_OUTPUT){
            scommand_set_redir_out(cmd, comando);
        }
        // una vez guardado el scommand, liberamos la memoria
        free(comando);
        comando = parser_next_argument(p, &arg);  
    }

    if (scommand_is_empty(cmd)){ 
        scommand_destroy(cmd);
        cmd = NULL;
    }
    
    return cmd;
}


/**
 * @brief Parsea y valida todo un pipeline
 * 
 * @param p - comandos en pipe a parsear
 * REQUIRES:
 *     parser != NULL && !parser_at_eof(parser)
 * ENSURES:
 *     No se consumió más entrada de la necesaria
 *     El parser esta detenido justo luego de un \n o en el fin de archivo.
 *     Si lo que se consumió es un pipeline valido, el resultado contiene la
 *     estructura correspondiente.
 */
pipeline parse_pipeline(Parser p) {
    assert(p != NULL && !parser_at_eof(p));

    pipeline result = pipeline_new(); 
    scommand cmd = NULL;
    bool error = false, another_pipe = true; 

    // parsea y valida comando por comando del pipe
    cmd = parse_scommand(p);
    error = (cmd==NULL); 
    while (another_pipe && !error) { 
        pipeline_push_back(result, cmd);  // agrega el comando simple +args (scommand) al pipeline
        parser_op_pipe(p, &another_pipe ); 

        if (another_pipe){ 
            cmd = parse_scommand(p);
            error = (cmd == NULL); 
        }   
    }

    // Detecta si hay ejecucion en segundo plano (&) y configura el pipeline para NO esperar
    bool background = false; 
    parser_op_background(p, &background); 
    parser_skip_blanks(p); 
    if (background){
        pipeline_set_wait(result, false );
    }
    
    bool n_line = false ; 
    parser_garbage (p, &n_line); 
    
    if(error){
        pipeline_destroy(result);
        result = NULL;
    }

    return result; 
} 