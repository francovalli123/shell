/* Shell - Idea general: se ingresa un comando, se hace un fork y se lo ejecuta con un exec */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

// Prototipos
char** tokenizer(char* cmd);
void fchild(int);   // manejador de la señal sigchld


// Programa principal
int main(int argc, char **argv) {
    // Instala el handler SIGCHLD
    signal(SIGCHLD, fchild);

    pid_t pid;
    char comando[256];  // buffer de 256

    // Shell activo
    while (1) {
        int status;
        int background = 0; // Asumo que es foreground

        printf(">> ");
        fflush(stdout);
        fgets(comando, sizeof(comando), stdin); // Se ingresa el siguiente comando
        comando[strcspn(comando, "\n")] = '\0'; // Eliminar el salto de linea

        if (strcmp(comando, "exit") == 0) { 
            break;  // Termina con "exit"
        }

        char ** args = tokenizer(comando);
        int length = 0;

        while (args[length] != NULL) length++;


        if (length > 0 && strcmp("&", args[length-1]) == 0){
            background = 1;
            args[length-1] = NULL; // Se quita el &
        }

        pid = fork();

        if(pid == 0) {  // Proceso hijo
            execvp(args[0], args); 
            fprintf(stderr, "Sos un boludo. Ese comando no existe.\n");
            _exit(1);

            for(int i = 0; length + 1; i++) {
                free(args[i]);  // Liberar memoria de las palabras
            }

            free(args); // Liberar memoria del array    
            exit(42);   // El hijo termina con un exit code 42       
        }

        if (!background) wait(&status);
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

// Handler de la señal de SIGCHLD para matar zombies
void fchild(int signo) {
    int estado = 0;
    pid_t pidh;

    // Verifico si hay procesos background finalizados (zombies) 
    while ((pidh = waitpid(-1, &estado, WNOHANG)) > 0) {
        char buf[128];
        int len = 0;

        len += snprintf(buf + len, sizeof(buf) - len, "Proceso [%d] finalizado, retorno ", pidh);
        if (WIFEXITED(estado)) {
            len += snprintf(buf + len, sizeof(buf) - len, "%d", WEXITSTATUS(estado));
        } else if (WIFSIGNALED(estado)) {
            len += snprintf(buf + len, sizeof(buf) - len, "%d", WTERMSIG(estado));
        } else {
            len += snprintf(buf + len, sizeof(buf) - len, "%d", estado);
        }
        len += snprintf(buf + len, sizeof(buf) - len, "\n>> "); // Imprime de nuevo el prompt 
        write(STDOUT_FILENO, buf, len);
    }
}