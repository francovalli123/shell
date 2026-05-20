/* Shell - Idea general: se ingresa un comando, se hace un fork y se lo ejecuta con un exec */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>

// Prototipos
char** tokenizer(char* cmd);

// Programa principal
int main(int argc, char **argv) {
    pid_t pid;
    char comando[256];  // buffer de 256

    while (1) {
        fgets(comando, sizeof(comando), stdin); // Se ingresa el siguiente comando
        comando[strcspn(comando, "\n")] = '\0'; // Eliminar el salto de linea

        if (strcmp(comando, "exit") == 0) { 
            break;  // Termina con "exit"
        }

        pid=fork();

        if(pid == 0) {  // Proceso hijo
            char ** args = tokenizer(comando);

            execvp(args[0], args); 

            for(int i = 0; sizeof(args)/sizeof(args[0]) + 1; i++) {
                free(args[i]);  // Liberar memoria de las palabras
            }

            free(args); // Liberar memoria del array
        }

    }
    
    return 0;
}

// Implementación de funciones

// Separa el comando en palabras
char** tokenizer(char* cmd) {
    char **args = NULL; // Array dinamico de punteros a char
    int k = 0;  // Contador de palabras
    char *token;

    // Busca el primer caracter que no sea un delimitador y lo marca como inicio del token. Luego busca el siguiente delimitador y lo reemplaza con \0
    token = strtok(cmd, " \t\n");
    while (token != NULL) { // strtok devuelve NULL cuando ya no quedan mas tokens
        // Redimensiona el array para añadir un nuevo puntero
        args = (char **) realloc(args, (k+1) * sizeof(char*));

        // Asigna memoria para la palabra y la copia
        args[k] = (char *)malloc((strlen(token) + 1) * sizeof(char));
        strcpy(args[k], token);

        k++;

        // Se pasa NULL para seguir procesando la misma cadena
        token = strtok(NULL, " \t\n");
    }

    // Aumenta el tamaño del array para tener una posición mas
    args = (char**)realloc(args, (k+1) * sizeof(char*));

    args[k] = NULL;   
    
    return args;
}
