#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <limits.h>
#include <linux/limits.h>
#include <fcntl.h>

int main() {
    char line[1024];
    char cwd[PATH_MAX];

    while (1)
    {
        // get the file in which the process is located
        if (getcwd(cwd, sizeof(cwd)) != NULL){
            printf("\033[1;32m%s >\033[0m ", cwd);
        } 
        else 
        {
            perror("getcwd() error");
            printf("shell >");
        }


        // get the input
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }

        // divide the command in segments
        line[strcspn(line, "\n")] = '\0';

        char *args[64];
        int i = 0;

        args[i] = strtok(line, " ");

        while (args[i] != NULL && i < 63)
        {
            i++;
            args[i] = strtok(NULL, " ");
        }
        
        args[i] = NULL;

        // no command entered
        if (args[0] == NULL) continue;

        // exit command
        if (strcmp(args[0], "exit") == 0) {
            printf("Exiting the shell...\n");
            break;
        }

        // cd command
        if (strcmp(args[0], "cd") == 0){
            if (args[1] == NULL){
                fprintf(stderr, "Error: An argument was expected for cd\n");
            }
            else
            {
                if (chdir(args[1]) != 0) {
                    perror("Error in cd");
                }
            }
            continue;
        }

        // create a child to run the command
        int pid = fork();

        if (pid < 0)
        {
            // error
            perror("Error while creating the process");
        }
        else if (pid == 0)
        {
            // child

            // desciptor
            int i = 0;
            char *exit_file = NULL;

            while (args[i] != NULL)
            {
                if (strcmp(args[i], ">") == 0){
                    exit_file = args[i+1];
                    args[i] = NULL;
                    break;
                }
                i++;
            }
            
            if (exit_file != NULL) {
                int fd = open(exit_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if (fd < 0){
                    perror("Error al abrir el archivo");
                    exit(EXIT_FAILURE);
                }

                dup2(fd, STDOUT_FILENO);
                close(fd);
            }

            // execute de command
            if  (execvp(args[0], args) == -1) {
                perror("Command not found");
                exit(EXIT_FAILURE);
            }
        }
        else
        {
            // parent
            wait(NULL);
        }
    }
}