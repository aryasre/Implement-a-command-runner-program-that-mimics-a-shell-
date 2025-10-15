#include<stdio.h>
#include<stdlib.h>
#include<unistd.h> //execlp
#include<sys/wait.h>

int main(int argc, char *argv[])
{

    if(argc < 2)
    {
        fprintf(stderr, "Usage: %s <command> [args]\n", argv[0]);  //pass the command and args as CLA
        exit(1);
    }

    printf("minishell$: %s\n",argv[1]);  //printing the shell prompt
    pid_t pid = fork();      //create a child process to run the command
     const char *cmd = argv[1];
    
    if(pid < 0)
    {
        perror("fork failed");
        exit(1);
    }
    else if(pid == 0)
    {
        execvp(cmd, &argv[1]); //exec inside the child process to run the command being passed
        perror("execvp failed");
        exit(1);
    }
    else
    {
          int status;
          waitpid(pid,&status,0);  // wait till child process finish execution and collect the exit status
          printf("Finished executing command...\n");
    }


     return 0;
}