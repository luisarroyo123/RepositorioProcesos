#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>

int contadorSenales=0;
int fd[2];

void manejadorPadre(int senal){
    read(fd[0], &contadorSenales, sizeof(int));
    printf("\n%d El padre (%d) recibe la señal %d \n", contadorSenales+1, getpid(), 
    senal);

}

int main(){

    __pid_t pidProceso, pidHijo, pidPadre;
    int salida=0;
    int numSenales=0;
    pipe(fd);
    pidPadre=getpid();

    pidProceso=fork();
    
    switch (pidProceso){

        //Si el proceso no se puede crear
        case -1:
            printf("Error al crear el proceso.");
            salida=-1;
        break;
        //Entramos en el proceso hijo
        case 0:
            

            printf("¿Qué numero de señales quieres enviar al padre?");
            scanf("%d", &numSenales);

            for (contadorSenales=0; contadorSenales<numSenales; contadorSenales++){
                printf("\nProceso hijo %d", getpid());
                write(fd[1], &contadorSenales, sizeof(int));
                kill(pidPadre, SIGUSR1);
                sleep(1);
            }
            kill(pidPadre, SIGKILL);
        break;
        //Entramos en el hijo padre
        default: 
            signal(SIGUSR1, manejadorPadre);
            while(true){
                printf("\n\tProceso padre %d", getpid());
                pause();
            }
        break;
    }
    printf("\nTermina proceso hijo=>%d padre=>%d.\n", getpid(), pidPadre);
    return salida;


}