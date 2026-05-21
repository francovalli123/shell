### SHELL 
Implementación del programa Shell (en su versión más completa, que soporta procesosforeground y background)

Para ingresar un comando en background, se debe escribir "&" al final del comando.
El programa hace uso de la señal SIGCHLD para verificar la finalización de procesos en background para evitar la existencia de procesos zombies. 
El programa termina cuando el usuario ingresa el comando “exit”. 
