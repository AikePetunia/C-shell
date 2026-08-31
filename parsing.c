#include <stdlib.h>
#include <stdbool.h>

#include "parsing.h"
#include "parser.h"
#include "command.h"

static scommand parse_scommand(Parser p) {
    /* Devuelve NULL cuando hay un error de parseo */ 
    scommand cmd = scommand_new(); // creo un nuevo comando
    arg_kind_t arg; // lo creo solamente pq parser_next_argument lo necesita (no sé bien par que )
    char *comando = NULL ;
    comando = parser_next_argument(p, &arg ); // lo guardo en comado (la primera palabra)
    parser_skip_blanks(p);//
    
    if (!scommand_is_empty(cmd)) // si el cmd no es vacio entra aqui y hace el proceso 
    {
    while (comando != NULL) // esto se hace siemrpe y cuando el comando no sea nulo 
    {
        if (arg ==  ARG_INPUT){
        scommand_set_redir_in(cmd, comando); // si el arg es una redireccion de entrada 
        } else if (arg == ARG_NORMAL){
            scommand_push_back(cmd, comando); // si es e nombre del comando 
        } else if (arg == ARG_OUTPUT){
            scommand_set_redir_out(cmd, comando);// si es una redireccion de salida 
        }
        comando = parser_next_argument(arg, comando);// pasa a lo siguiente escrito / la siguiente palabra 
            
    } 

    } else if (scommand_is_empty(cmd)){ // Si es vacio entra aqui y de paso libera cualquier cosa que pudiera ocupar memoria 
        scommand_destroy(cmd);
        cmd = NULL;
      
    }
    
    
    return cmd;
}

pipeline parse_pipeline(Parser p) {
    pipeline result = pipeline_new(); // crea una nueva pipe
    scommand cmd = NULL;
    bool error = false, another_pipe = true; 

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
    /* Opcionalmente un OP_BACKGROUND al final */ // y este datazo >:(  
   
    //creo que ahora toca ver si analiza los & , cuestion.... NO SÉ MIERDA >:(

    // los & al final sirven para efectuar un programa an segundo plano , es decir efectuar pero seguir usando ña terminal 

    /*creo que puedo usar la funcion parser_op_background para ver si al final hay un &
    pero se necesita un bool, emmmtonses voy a creear un bool y la queso :)  
    */

    bool background = false; // la creo solamente pq me lo pide la función , la coloque en false pq 
    parser_op_background (p, &background); // esta funcion me dice si hay o no un &
    if (background){
    pipeline_set_wait(result,background);// la funcion espera, supongamos una instrucción
    }
    
    //el primer if(background) e if (error) no son lo mismo , con el primero se segura que haya pipeline
    //con el segundo , si no hay nada , devuele NULL
    parser_skip_blanks(p); // borra los espacios en blanco 

    // creo que tambien debo borrar o ver que pasa con \n

    bool n_line = false ; //??
    parser_garbage (p, &n_line); 
    
    if(error){
        pipeline_destroy(result);
        result = NULL;
    }

    return result; 
} 