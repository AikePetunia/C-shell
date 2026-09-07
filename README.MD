# MyBash - Laboratorio 1 (Sistemas Operativos 2026)

## Instrucciones de Compilación y Ejecución
Requiere instalar las dependencias previas:

```sh
sudo apt-get install libglib2.0-dev check
```

Para compilar mybash
```sh
make
./mybash
```

Para correr los tests:
```sh
# Pruebas de command.c (scommand y pipeline):
make test-command
# Pruebas de parsing.c:
make test-parsing
# Pruebas para todos los módulos juntos:
make test
# Pruebas de manejo de memoria en los módulos:
make memtest

# Limpiar archivos anteriores
make clean
```

## Descripción de Archivos Principales
-> ´mybash´
Módulo principal, donde reside el ciclo REPL. Se encarga de instanciar el parser sobre la entrada estándar, y de invocar a parsing y execute para transformar cada línea en un pipeline y ejecutarlo.

-> ´parsing´
Módulo de procesamiento de la entrada del usuario usando un parser, el parser le da flexibilidad a los comandos introducidos, como por ejemplos comandos con muchos espacios al estilo ´´´ls           -l    ´´´. Actua como traductor con ayuda del TAD parser.

-> ´execute´ 
Módulo ejecutor de comandos, administra las llamadas al sistema operativo, del estilo si es una llamada interna (builtin) o no. orquesta la creación de procesos (fork, execvp), arma las tuberías (pipe) y maneja la redirección de entrada/salida (dup2, open, close).

-> ´parser´
Módulo TAD de bajo nivel, tipo caja negra provista por la catedra.

-> ´builtin´
Módulo que implementa los comandos internos del intérprete de comandos, tales como ´cd´, ´help´, ´exit´, con facilidad de agregar nuevos comandos internos.

-> ´command´
Módulo con las definiciones de los TADs para representar comando, que encapsula la memoria y comportamiento de los Tipos Abstractos de Datos fundamentales del proyecto: scommand (comando simple con sus argumentos y redirecciones) y pipeline (secuencia de comandos unidos por pipes).

## Metodología de Trabajo en Equipo
Trabajamos de manera asincrónica, ya que resultó difícil coordinar por los diferentes horarios que tenemos c/u. Utilizamos WhatsApp para comunicación rápida y creamos un servidor de Discord para organizar de forma fácil este laboratorio y los siguientes. Dividimos la categoría de cada canal `LABXX` en los siguientes canales (Esta metodologia es probable que perdure en todos los labs):
*   **general:** Para discutir sobre el laboratorio (bugs, errores, dudas generales, etc)
*   **archivos:** Para compartir guias de estudio, documentación sobre *system calls*, el enlace al repositorio, documentacion y uso de GLib, enunciados y fechas de entrega, todo dado por la catedra
*   **commits:** Canal de notificaciones sobre los commits realizados
*   **Canal de voz:** Por si coincidíamos en horarios y nos conectábamos para revisar código juntos

Para facilitar la lectura y uso del código, usamos [esta extension para comentarios](https://marketplace.visualstudio.com/items?itemName=aaron-bond.better-comments) 

### **Manejo del repositorio:**
Para la primera entrega, al concentrar el trabajo principalmente en un solo archivo, la coordinación fue directa y el código no tiene dependencias cruzadas. La regla básica de trabajo era realizar un `git pull` antes de empezar:
*   **Con conflictos de merge:** El que trabajaba en el codigo, revisaba el canal de *commits* para entender qué se había modificado o eliminado además de leer lo que se traia y tiraba git sobre el merge, y así decidir correctamente con que cambios quedarse para resolver el conflicto.
*   **Sin errores en el pull:** Se continuaba trabajando con normalidad.

Al finalizar, se hacía un *commit* del trabajo, siempre detallando en el mensaje qué función se había implementado, si quedaba algo pendiente, y asegurando previamente que el código compilara y pasara los tests.

## Distribucion de tareas
- Diego Valentino Honorato Bonetto (Aike): Organizar forma de trabajar y comunicar, programar parte de los scommand, execute, corregir y asistir haciendo pair programming.
- Martin Alejandro Baez Suarez: Programar el tad pipeline, fixes varios y manejo de zombies. 
- Facundo Rojas Slaguero: Implemetancion completa de execute.c, aportes basicos a los scommands, fix de algunos errores
- Eugenia Chico : Programación los scommand, parsing completo, test, ajustes de semantica.

## Uso de Asistentes de IA
*   Resolución de dudas sobre el funcionamiento de la biblioteca **GLib** (comparación entre funciones similares en la documentación oficial, búsqueda de ejemplos de uso, etc.).
*   Consultas rápidas sobre sintaxis, entender los test, definiciones de conceptos y semantica del lenguaje.
*   Funcionamiento de las syscalls (diferencias, cuales usar, etc). Le dimos el google slides a gemini y nos guiabamos a partir de ahí.

## Enlace al Video
https://youtu.be/ZIF70Fp49Zs