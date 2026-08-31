#include "command.h"
#include <glib.h> // GSList, GList, GQueue y GSequence
#include <stdio.h>
#include <assert.h>
#include "strextra.h"

/***************************** 
 * scomand: Single Commands
 
 Una secuencia de palabras donde la primera es el comando
 y las siguientes sus argumentos. Resultan opcionales dos redirectores, uno de entrada y otro de
 salida. Ejemplos:
 ls -l Makefile
 wc archivo.c > estadisticas.txt
*****************************/

/**
 * @brief Estructura de un comando simple
 * 
 * Mantiene la lista de argumentos del comando y las rutas 
 * de los archivos para las redirecciones (si existen).
 */
struct scommand_s {
    GList * args;         // Lista enlazada de strings con los argumentos (el 1ro es el comando) 
    char * redir_in;      // Archivo de redirección de entrada (NULL si no hay) 
    char * redir_out;     // Archivo de redirección de salida (NULL si no hay)
};

/*
struct GList {
  gpointer data;
  gpointer next;
  gpointer prev;
}
  ! LEER: https://docs.gtk.org/glib/struct.List.html (para metodos, funciones, helpers, etc)
*/

/**
 * @brief Crea un comando nuevo vacio
 * 
 * Asigna nueva memoria para el comando, y deja los in,out en NULL para
 * dejar las redirecciones vacias 
 *
 * @returns Comando simple sin cadena y redirecciones vacias.
 * 
 * Ensures: result != NULL && scommand_is_empty (result) &&
 *  scommand_get_redir_in (result) == NULL &&
 *  scommand_get_redir_out (result) == NULL
*/
scommand scommand_new(void){
    scommand result = NULL;
    // para crear un nuevo comando me debo asegurar alojar un espacio en memoria y inicializar todo el struct como null
    result = malloc(sizeof(struct scommand_s));
    result->args = NULL;
    result->redir_in = NULL;
    result->redir_out = NULL;
    assert(result != NULL && scommand_is_empty(result) && scommand_get_redir_in(result) == NULL && scommand_get_redir_out(result) == NULL);
    return result;
}

/**
 * @brief Destruye un comando simple
 * 
 * Libera memoria del comando, y se aseguro de hacerlo de manera correcta
 * 
 * @param self Comando simple a destruir y liberar
 * 
 * @returns Comando destruido (NULL)
 * 
 * Requires: self != NULL
 * Ensures: result == NULL
 */
scommand scommand_destroy(scommand self){
    assert(self != NULL);
    g_list_free_full(self->args, free);

    free(self->redir_in);
    free(self->redir_out);
    free(self);

    return NULL;
}


/* Modificadores */

 /**
  * @brief agrega un argumentos a los comandos
  * 
  * Agrega los los arguemtnso al final de la lista, se llama:
  *  scommand_push_back(mi_comando, "ls");
  *  scommand_push_back(mi_comando, "-l");
  *  scommand_push_back(mi_comando, "/tmp");
  * -> termina como: ls -l /tmp
  * 
  * @param self Comando simple al que se le agrega el argumento
  * @param argument Argumento que iria junto al comando
  * 
  * @returns comando + argumento
  * Requires: self!=NULL && argument!=NULL
  * Ensures: !scommand_is_empty()
  * 
  */
 void scommand_push_back(scommand self, char * argument){
     assert(self != NULL && argument != NULL);
     self->args = g_list_append(self->args, argument);
     assert(!scommand_is_empty(self));
 }

/**
 * @brief Saca el argumento del comando dado
 * 
 * Borra el argumento de un comando recibido, asegurandose de hacerlo 
 * correctamente, liberando la memoria ocupada.
 * 
 * Requires: self!=NULL && !scommand_is_empty(self)
 */
void scommand_pop_front(scommand self) {
    assert(self != NULL && !scommand_is_empty(self));

    // Liberar el string apuntada por el primer nodo
    char *front_str = (char *) self->args->data;
    free(front_str);

    // Eliminar el nodo de la lista
    self->args = g_list_delete_link(self->args, self->args);
}

/**
 * @brief define la redireccion de entrada
 * 
 * recibe un comando simple, estableciento su redireccion de entrada
 * 
 * Requires: self!=NULL
 */
 void scommand_set_redir_in(scommand self, char * filename){
    assert(self != NULL); // self no nulo
    free(self->redir_in);
    self->redir_in = filename;  
  
 }
/**
 * @brief define la redireccion de salida
 * 
 * recibe un comando simple, estableciento su redireccion de salida
 * 
 * Requires: self!=NULL
 */
 void scommand_set_redir_out(scommand self, char * filename){
    assert(self != NULL);
    free(self->redir_out);  
    self->redir_out = filename;
 }


/* Proyectores */

/**
 * @brief Corrobora si el comando está vacio (longitud 0)
 * 
 * @param self Comando simple a corroborar si está vacio (const, read only variable)
 *
 * @return Bool de si el comando está vacio o no
 * Requires: self!=NULL
 */
bool scommand_is_empty(const scommand self){
    assert(self != NULL);
    return (scommand_length(self) == 0);
}

/**
 * @brief Evalua el largo del comando
 * 
 * usa GLib para leer el largo del comando
 * 
 * @param self Comando simple a consultar (const, read only variable)
 * 
 * @returns longitud de la secuencia de cadaenas que contiene el comando simple 
 * 
 * Requires: self!=NULL
 * Ensures: (scommand_length(self)==0) == scommand_is_empty()
 */
unsigned int scommand_length(const scommand self){
    assert(self!=NULL);
    return g_list_length(self->args);
}

/**
 * @brief obtiene el primer elemento del comando (su nombre)
 * 
 * @param self Comando simple a consultar.
 * 
 * @return puntero al string del frente del comando simple.
 * 
 * Requires: self != NULL && !scommand_is_empty(self)
 * Ensures: result != NULL
 */
char * scommand_front(const scommand self){
    assert(self!=NULL && !scommand_is_empty(self));
    char * frs_args = self->args->data;
    return frs_args;
}

 /**
  * @brief Obtiene los nombres de archivos a donde redirigir la entrada
  * 
  * @param self Comando simple a convertir (const, read only variable)
  * 
  * @returns el archivo de entrada
  *  Requires: self!=NULL
  */
char * scommand_get_redir_in(const scommand self){
    assert(self != NULL);
    return self->redir_in;
}

 /**
  * @brief Obtiene los nombres de archivos a donde redirigir la salida
  * 
  * @param self Comando simple a convertir (const, read only variable)
  * 
  * @returns el archivo de salida
  * Requires: self!=NULL
  */
char * scommand_get_redir_out(const scommand self){
    assert(self != NULL);
    return self->redir_out;
}

/**
 * @brief Serializa un comando simple en un string.
 * 
 * Recorre cada argumento y redirección del comando recibido, convirtiendolo 
 * a un formato de texto plano, ideal para debugging o logging estilo pretty printer
 * 
 * @param self Comando simple a convertir (const, read only variable)
 * 
 * @return String con el comando serializado. IMPORTANTE: El llamador es 
 * dueño de este string y debe liberar su memoria haciendo free().
 * 
 * Requires: self!=NULL
 * Ensures: scommand_is_empty(self) ||
 *   scommand_get_redir_in(self)==NULL || scommand_get_redir_out(self)==NULL ||
 *   strlen(result)>0
 */
char * scommand_to_string(const scommand self){
    assert(self != NULL);
    char *result = strmerge("", "");
    
    GList * nodo = self->args;
    while(nodo != NULL){
        char *tmp1 = strmerge(result, (char *) nodo->data);
        free(result);

        char *tmp2 = strmerge(tmp1, " ");
        free(tmp1);

        result = tmp2;
        nodo = nodo->next;
    }
    if (self->redir_in != NULL) {
        char *tmp1 = strmerge(result, "< ");
        free(result);

        char *tmp2 = strmerge(tmp1, self->redir_in);
        free(tmp1);

        char *tmp3 = strmerge(tmp2, " ");
        free(tmp2);

        result = tmp3;
    }

    if (self->redir_out != NULL) {
        char *tmp1 = strmerge(result, "> ");
        free(result);

        char *tmp2 = strmerge(tmp1, self->redir_out);
        free(tmp1);

        char *tmp3 = strmerge(tmp2, " ");
        free(tmp2);

        result = tmp3;
    }

    return result;
}


/**************************** 
 * Pipe commands
  
 Una tubería (pipeline) es una secuencia de comandos simples conectados por el operador pipe
(que se corresponde con el símbolo '|') y con un terminador opcional que indica si el shell debe
esperar la terminación del comando antes de permitir ejecutar uno nuevo.
*****************************/

/**
 * @brief Secuencia de comandos simples que se ejecutarán en un pipeline
 * 
 * Crea y coloca los archivos tipo pipe 
 */
struct pipeline_s {
    GList * scmds;  // Comandos que se van a color pipe
    bool wait;      // util para & (Segundo plano)
};

/**
 * @brief Crea una serie de comandos simples en pipeline vacios
 * 
 * Asigna nueva memoria para los comandos, y deja los in,out en NULL para
 * dejar las redirecciones vacias 
 *
 * @returns serie de comandos simples para pipeline con redirecciones vacias.
 * 
 * Ensures: result != NULL
 *  && pipeline_is_empty(result)
 *  && pipeline_get_wait(result)
*/
pipeline pipeline_new(void){
     // para crear un nuevo pipe me debo asegurar alojar un espacio en memoria y inicializar todo el struct como null
    pipeline result = malloc(sizeof(struct pipeline_s)); 
    assert(result != NULL );
    result->scmds = NULL;
    result->wait = true;
    assert(result != NULL  && pipeline_is_empty(result) && pipeline_get_wait(result));
    return result;
}

/**
 * @brief Destruye un pipeline
 * 
 * Libera memoria del comando, y se aseguro de hacerlo de manera correcta
 * 
 * @param self pipe a destruir y liberar
 * 
 * @returns pipe destruido (NULL)
 * 
 * Requires: self != NULL
 * Ensures: result == NULL
 */
pipeline pipeline_destroy(pipeline self){
    assert(self != NULL);

    GList* nodo = self->scmds;

    while (nodo != NULL) {
        scommand_destroy(nodo->data);
        nodo = nodo->next;
    }

    g_list_free(self->scmds);

    free(self);
    return NULL;
}

/* Modificadores */

 /**
  * @brief agrega argumentos a los comandos en pipe
  * 
  * @param self pipeline al cual agregarle el comando simple.
  * @param sc Argumentos a agregar a los comandos en pipe
  * 
  * @returns comandos + argumentos
 * Requires: self!=NULL && sc!=NULL
 * Ensures: !pipeline_is_empty()
  */
void pipeline_push_back(pipeline self, scommand sc){
    assert(self!=NULL && sc!=NULL);
    self->scmds = g_list_append(self->scmds,sc);
    assert(!pipeline_is_empty(self));
}

/**
 * @brief Saca el argumento de los comandos en pipe dados
 * 
 * Borra el argumento de un comando recibido, asegurandose de hacerlo 
 * correctamente, liberando la memoria ocupada.
 * 
 * Requires: self!=NULL && !pipeline_is_empty(self)
 */
void pipeline_pop_front(pipeline self){
    assert(self!=NULL && !pipeline_is_empty(self));

    scommand front_scmd = self->scmds->data;
    scommand_destroy(front_scmd);

    self->scmds = g_list_delete_link(self->scmds, self->scmds);
}

 /**
  * @brief Define si el pipeline tiene que esperar o no
  * 
  * @param self pipeline que quiere ser establecido en su atributo de espera
  * @param w Bool de espera (wait)
  * 
  * Requires: self!=NULL
  */
void pipeline_set_wait(pipeline self, const bool w){
    assert(self!=NULL);

    self->wait = w;
}


/* Proyectores */

/**
 * @brief Indica si la secuencia de comandos simples tiene longitud 0.
 * 
 * @param self Pipeline a decidir si está vacio.
 * 
 * @returns Si está vacio de comandos simples el pipeline
 * 
 * Requires: self!=NULL
 */
bool pipeline_is_empty(const pipeline self){
    assert(self != NULL);

    return pipeline_length(self) == 0;
}

/**
 * @brief da la longitud de la secuencia de comandos simples que estan en pipe
 * 
 * @param self Pipeline de comandos simples a contar su longitud
 * 
 * @returns length de comandos en pipe
 * Requires: self!=NULL
 * Ensures: (pipeline_length(self)==0) == pipeline_is_empty()
 */
unsigned int pipeline_length(const pipeline self){
    assert(self != NULL);
    return g_list_length(self->scmds);
}

/**
 * @brief devuelve el comando simple de adelante de la secuencia
 * 
 * @param self pipelione al cual convierte cual es el comando simple del frente que hay
 * 
 * @returns comando simple del frente. El comando devuelto sigue siendo
 *      propiedad del TAD.
 *      El resultado no es un "const scommand" ya que el llamador puede
 *      hacer modificaciones en el comando, siempre y cuando no lo destruya.
 * Requires: self!=NULL && !pipeline_is_empty(self)
 * Ensures: result!=NULL
 * 
 * 
 */
scommand pipeline_front(const pipeline self){
    assert(self!=NULL && !pipeline_is_empty(self));

    return (scommand) self->scmds->data;
}

/**
 * @brief Consulta si el pipeline tiene que esperar o no
 * 
 * @param pipeline a decidir si hay que esperar
 * 
 * @returns si habra que esperar el pipeline
 * requires: self != NULL
 */

bool pipeline_get_wait(const pipeline self){
    assert(self!=NULL);

    return self->wait;
}

/**
 * @brief serializar del pipeline en una cadena
 *  
 * @param self pipeline a convertir.
 *  
 * 
 * @returns una cadena con la representación del pipeline similar
 *     a lo que se escribe en un shell. Debe destruirla el llamador
 * 
 * Requires: self!=NULL
 * Ensures: pipeline_is_empty(self) || pipeline_get_wait(self) || strlen(result)>0
 */

char * pipeline_to_string(const pipeline self) {
    assert(self != NULL);
    char *result = strmerge("",""); 

    GList * nodo = self->scmds;

    while(nodo != NULL){
        // Guardo el comando actual en un string
        char* cmd_actual = scommand_to_string(nodo->data);
        // Lo concateno con el resultado en una variable temporal
        char* tmp1 = strmerge(result, cmd_actual);
        free(result);
        free(cmd_actual);

        // Le ponemos un pipe si hay un comando después
        if (nodo->next != NULL) {
            char *tmp2 = strmerge(tmp1, " | ");
            free(tmp1);
            result = tmp2;
        } else {
            result = tmp1;
        }

        nodo = nodo->next;
    }

    // Si no hay que esperar el proceso, agregar el & final
    if (!self->wait) {
        char *tmp = strmerge(result, " &");
        free(result);
        result = tmp;
    }
    
    return result;
}

// ! TESTING: make test-command 