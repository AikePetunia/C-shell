# MyBash - Laboratorio 1 (Sistemas Operativos 2026)

## Instrucciones de Compilación y Ejecución
Requiere:
```sh
sudo apt-get install libglib2.0-dev check
```
Luego:
```sh
# Pruebas de command.c (scommand y pipeline):
make test-command
# Pruebas de parsing.c:
make test-parsing
# Pruebas para todos los módulos juntos:
make test
# Pruebas de manejo de memoria en los módulos:
make memtest
```

## Descripción de Archivos Principales

## Metodología de Trabajo en Equipo
Trabajamos de manera asincrónica, ya que resultó difícil coordinar por los diferentes horarios que tenemos c/u. Utilizamos WhatsApp para comunicación rápida y creamos un servidor de Discord para organizar de forma fácil este laboratorio y los siguientes. Dividimos la categoría de cada canal `LABXX` en los siguientes canales:
*   **general:** Para discutir sobre el laboratorio (bugs, errores, dudas generales, etc)
*   **archivos:** Para compartir guias de estudio, documentación sobre *system calls*, el enlace al repositorio, documentacion y uso de GLib, enunciados y fechas de entrega, todo dado por la catedra
*   **commits:** Canal de notificaciones sobre los commits realizados
*   **Canal de voz:** Por si coincidíamos en horarios y nos conectábamos para revisar código juntos

Para facilitar la lectura y uso del código, usamos la extension [esta extension para comentarios](https://marketplace.visualstudio.com/items?itemName=aaron-bond.better-comments) 

### **Manejo del repositorio:**
#### [Primera entrega]
Para la primera entrega, al concentrar el trabajo principalmente en un solo archivo, la coordinación fue directa y el código no tiene dependencias cruzadas. La regla básica de trabajo era realizar un `git pull` antes de empezar:
*   **Con conflictos de merge:** El que trabajaba en el codigo, revisaba el canal de *commits* para entender qué se había modificado o eliminado además de leer lo que se traia y tiraba git sobre el merge, y así decidir correctamente con que cambios quedarse para resolver el conflicto.
*   **Sin errores en el pull:** Se continuaba trabajando con normalidad.

Al finalizar, se hacía un *commit* del trabajo, siempre detallando en el mensaje qué función se había implementado, si quedaba algo pendiente, y asegurando previamente que el código compilara y pasara los tests.

#### [Segunda entrega]


## Uso de Asistentes de IA
#### [Primera entrega]
*   Resolución de dudas sobre el funcionamiento de la biblioteca **GLib** (comparación entre funciones similares en la documentación oficial, búsqueda de ejemplos de uso, etc.).
*   Consultas rápidas sobre sintaxis, entender fácilmente los test, definiciones de conceptos y semantica del lenguaje

## Enlace al Video