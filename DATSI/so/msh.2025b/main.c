                                                                                                                                                                                                                    main.c
/*-
GNU nano 7.2          
 * main.c
 * Minishell C source
 * Shows how to use "obtain_order" input interface function.
 *
 * Copyright (c) 1993-2002-2019, Francisco Rosales <frosal@fi.upm.es>
 * Todos los derechos reservados.
 *
 * Publicado bajo Licencia de Proyecto Educativo Práctico
 * <http://laurel.datsi.fi.upm.es/~ssoo/LICENCIA/LPEP>
 *
 * Queda prohibida la difusión total o parcial por cualquier
 * medio del material entregado al alumno para la realización
 * de este proyecto o de cualquier material derivado de este,
 * incluyendo la solución particular que desarrolle el alumno.
 *
 * DO NOT MODIFY ANYTHING OVER THIS LINE
 * THIS FILE IS TO BE MODIFIED
 */

#include <stddef.h>     /* NULL */
#include <stdio.h>      /* setbuf, printf */
#include <stdlib.h>
#include <unistd.h>      // fork, execvp
#include <sys/wait.h>    // waitpid
#include <sys/types.h>   // pid_t
#include <string.h>      // strcmp
#include <fcntl.h>    // open, creat y constantes O_RDONLY, O_WRONLY, O_CREAT, O_TRUNC
#include <unistd.h>   // close, dup2

extern int obtain_order();              /* See parser.y for description */

int main(void)
{
        char ***argvv = NULL;
        int argvc;
        char **argv = NULL;
        int argc;
        char *filev[3] = { NULL, NULL, NULL };
        int bg;
        int ret;
        int status = 0;
        setbuf(stdout, NULL); /* esto hace que la salida y entrada no tiene buffer y que se envia directamente */
        setbuf(stdin, NULL);

        while (1) {
                fprintf(stderr, "%s", "msh> "); /* Prompt */
                ret = obtain_order(&argvv, filev, &bg);
                if (ret == 0) break;            /* EOF */
                if (ret == -1) continue;        /* Syntax error */
                argvc = ret - 1;                /* Line */
                if (argvc == 0) continue;       /* Empty line */

        argv = argvv[0];

        pid_t pid = fork();//Creamos proceso hijo.

        if (pid < 0) {//vemos si ha fallado el fork.
            perror("fork");
            continue;
        }

        if (pid == 0) { // hijo
                int fd;


                //REDIRECCIONES

                //entrada.
                if (filev[0]) { // si hay fichero de redirección lo usamos.
                        fd = open(filev[0], O_RDONLY); //Abrimos fichero de entrada en solo lectura
                        if (fd < 0) {
                                perror(filev[0]);
                                exit(1);//Comprobamos exito de open.
                        }
                        dup2(fd, 0); // redirige entrada
                        close(fd);
                }

                //salida.
                if (filev[1]) { //si hay fichero de redirección lo usamos.
                        fd = creat(filev[1], 0666);//Abre y trunca si ya existe, crea si no.
                        if (fd < 0) {
                                perror(filev[1]);
                                exit(1);//Comprobamos exito de open.
                        }
                        dup2(fd, 1); // redirige salida.
                        close(fd);
                }

                //error.
                if (filev[2]) { //si hay fichero de redirección lo usamos.
                        fd = creat(filev[2], 0666);//Abre y trunca si ya existe, crea si no.
                        if (fd < 0) {
                                perror(filev[2]);
                                exit(1);//Comprobamos exito de open.
                        }
                        dup2(fd, 2); // redirige error.
                        close(fd);
                }

            execvp(argv[0], argv);//ejecutamos mandato.
            perror(argv[0]); // solo si falla exec
            exit(1);

        } else { // padre
            if (!bg) {//Si no es en segundo plano espera activamente.
                waitpid(pid, &status, 0);
            } else {
                fprintf(stderr, "[%d]\n", pid);//Si es en segundo plano da su pid.
            }
        }

   }
return 0;
}






