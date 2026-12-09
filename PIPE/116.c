#include <stdio.h>
#include <err.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/stat.h>


int main(int argc, char* argv[]){
	if(argc!=2)err(1, "params");
	
	int fd[2];
	if(pipe(fd)<0)err(1, "pipe");

	pid_t pid=fork();
	if(pid<0)err(1, "pid");
	if(pid==0){
		close(fd[0]);
		if(dup2(fd[1], 1)<0)err(1, "dup2");
		close(fd[1]);
		execlp("cat", "cat", argv[1], (char*)NULL);
		err(1, "exec cat");
	}
	pid_t pid2 = fork();
	if(pid2<0)err(1, "pid2");
	if(pid2==0){
		close(fd[1]);
		if(dup2(fd[0], 0)<0)err(1, "dup 2");
		close(fd[0]);
		execlp("sort", "sort", (char*)NULL);
		err(1, "sort exec");
	}
	close(fd[0]);
	close(fd[1]);

	int status=0;
	if(wait(&status)<0)err(1, "wait");
	if(!WIFEXITED(status) || WEXITSTATUS(status)!=0)err(1, "status");
	if(wait(&status)<0)err(1, "wait");
	if(!WIFEXITED(status) || WEXITSTATUS(status)!=0)err(1, "status");
}
