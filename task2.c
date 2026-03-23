#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    char * argv1[] = {"cat", "Makefile", 0};
    char * argv2[] = {"head", "-4", 0};
    char * argv3[] = {"wc", "-l", 0};

    setbuf(stdout, NULL);

    int fd1[2];
    int fd2[2];

    if(pipe(fd1) == -1){
        perror("pipe error");
        exit(1);
    }
    if(pipe(fd2) == -1){
        perror("pipe error");
        exit(1);
    }   
    
    pid_t pid1 = fork();

    if(pid1 < 0){
        perror("fork error with pid1");
        exit(1);
    }
    if(pid1 == 0){
        printf("In CHILD-1 (PID=%d): executing command %s ...\n", getpid(), argv1[0]);
        if(dup2(fd1[1], STDOUT_FILENO) == -1){
            perror("dup2 error with pid1");
            exit(1);
        }
        close(fd1[0]);
        close(fd1[1]);
        close(fd2[0]);
        close(fd2[1]);
        execvp(argv1[0], argv1);
        perror("execvp error in pid1");
        exit(1);
    } 

    pid_t pid2 = fork();

    if(pid2 < 0){
        perror("fork error with pid2");
        exit(1);
    }
    if(pid2 == 0){
        printf("In CHILD-2 (PID=%d): executing command %s ...\n", getpid(), argv2[0]);
        if(dup2(fd1[0], STDOUT_FILENO) == -1){
            perror("dup2 error with pid2 in");
            exit(1);
        }
        if(dup2(fd2[1], STDOUT_FILENO) == -1){
            perror("dup2 error with pid2 out");
            exit(1);
        }

        close(fd1[0]);
        close(fd1[1]);
        close(fd2[0]);
        close(fd2[1]);
        execvp(argv2[0], argv2);
        perror("execvp error in pid2");
        exit(1);
    }


    pid_t pid3 = fork();

    if(pid3 < 0){
        perror("fork error with pid1");
        exit(1);
    }
    if(pid3 == 0){
        printf("In CHILD-1 (PID=%d): executing command %s ...\n", getpid(), argv1[0]);
        if(dup2(fd2[0], STDOUT_FILENO) == -1){
            perror("dup2 error with pid3");
            exit(1);
        }
        close(fd1[0]);
        close(fd1[1]);
        close(fd2[0]);
        close(fd2[1]);
        execvp(argv1[0], argv1);
        perror("execvp error in pid3");
        exit(1);
    } 

    close(fd1[0]);
    close(fd1[1]);
    close(fd2[0]);
    close(fd2[1]);

    int status;

    printf("In PARENT (PID=%d): successfully reaped child (PID=%d)\n", getpid(), waitpid(pid1, &status, 0));
    printf("In PARENT (PID=%d): successfully reaped child (PID=%d)\n", getpid(), waitpid(pid2, &status, 0));
    printf("In PARENT (PID=%d): successfully reaped child (PID=%d)\n", getpid(), waitpid(pid3, &status, 0));

    return 0;
}
