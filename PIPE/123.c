#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <err.h>
#include <stdint.h>

int main(int argc, char* argv[]){
	//int fd1=open(argv[1], RDONLY);
	int fd2=open(argv[2], O_CREAT|O_WRONLY|O_TRUNC, 0766);
	//if(fd1<0 || fd2<0)err(1, "open");

	int fd[2];
	if(pipe(fd)<0)err(1, "pipe");
	pid_t pid=fork();
	if(pid<0)err(1, "pid");
	if(pid==0){
		if(dup2(fd[1], 1)<0)err(1, "dup 1");
		close(fd[1]);
		close(fd[0]);

		execlp("cat", "cat", argv[1], (char*)NULL);
		err(1, "exec");
	}
	close(fd[1]);
	uint8_t byte;
	while(read(fd[0], &byte, sizeof(byte))!=0){
		if(byte==0x55)continue;
		if(byte==0x7D){
			if(read(fd[0], &byte, sizeof(byte))!=sizeof(byte))err(1, "read byte");
			uint8_t old_byte=byte^0x20;
			if(write(fd2, &old_byte , sizeof(old_byte))!=sizeof(old_byte))err(1, "write");
		}
		else{
			if(write(fd2, &byte , sizeof(byte))!=sizeof(byte))err(1, "write byte");
		}

	}
	close(fd[0]);
	int status=0;
	if(wait(&status)<0)err(1, "wait");
	if(!WIFEXITED(status) || WEXITSTATUS(status)!=0)err(1, "status");
	close(fd2);

}
