#include <stdlib.h>
#include <stdbool.h>

#include "parsing.h"
#include "parser.h"
#include "command.h"

static scommand parse_scommand(Parser p) {
    /* Devuelve NULL cuando hay un error de parseo */
    return NULL;
}

pipeline parse_pipeline(Parser p) {
    pipeline result = pipeline_new(); // crea una nueva pipe
    scommand cmd = NULL;
    bool error = false, another_pipe=true; 

    cmd = parse_scommand(p); // toma el primer pipe
    error = (cmd==NULL); /* Comando inválido al empezar */
    while (another_pipe && !error) { //todo sea true 

        pipeline_push_back ( result, cmd); //agrega elementos a una pipe
        parser_op_pipe(p, &another_pipe ); // la funcion ve un "|" , lo borra, avanza y ve que dice  another
        if (another_pipe){ // si hay un pipe veo que onda
            cmd = parse_scommand(p); // leo el pipe 
            error = (cmd == NULL); // chucha no hay pipe => error = true
        }   
    }
    /* Opcionalmente un OP_BACKGROUND al final */ // que se supone que tengo que hacer con este datazo >:(
    }
    //creo que ahora toxa ver si analiza los & , cuestion.... NO SÉ MIERDA >:(

    // los & al final sirven para efectuar un programa an segundo plano , es decir efectuar pero seguir usando ña terminal 

    /*creo que puedo usar la funcion parser_op_background para ver si al final hay un &
    pero se necesita un bool, emmmtonses voy a creear un bool y la queso :)
    */

    bool *background = true; // la creo solamente pq me lo pide la función
    parser_op_background (p, background); // No tendria que ser con &back.... 
    pipeline_set_wait (p, background);




    /* Tolerancia a espacios posteriores */
    /* Consumir todo lo que hay inclusive el \n */
    /* Si hubo error, hacemos cleanup */

    return NULL; // MODIFICAR
}

