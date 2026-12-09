#include <stdio.h>
#include <err.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/stat.h>

//cut -d':' -f7 /etc/passwd|uniq -c|sort
int main(void){
	char* commands[100][100]={
		{"cut", "-d", ":", "-f", "7", "/etc/passwd", (char*)NULL},
		{"uniq", "-c", (char*)NULL},
		{ "sort", (char*)NULL}
	};
	// write->read|write->read
	int size=3;
	int read_fd=-1;
	for(int i=0;i<size; i++){
		int fd[2];
		if(pipe(fd)<0)err(1, "pipe");
		pid_t pid=fork();
		if(pid<0)err(1, "fork");
		if(pid==0){
			// without i=0 (read)
			if(i!=0){
				if(dup2(read_fd,0)<0)err(1, "dup 0");
				close(read_fd);
			}
			//without size-1 (write)
			if(i!=size-1){
				close(fd[0]);
				if(dup2(fd[1], 1)<0)err(1, "dup 1");
				close(fd[1]);
			}
			if(i==size-1){
				close(fd[0]);
				close(fd[1]);
			}
			execvp(commands[i][0], commands[i]);
			err(1, "exec");
		}
		
		if(i!=0) close(read_fd);
		if(i!=size-1){
			close(fd[1]);
			read_fd=fd[0];	
		}
		if(i==size-1){
			close(fd[0]);
			close(fd[1]);
		}
	}
	int status=0;
	for(int i=0;i<size; i++){
		if(wait(&status)<0)err(1, "wait");
		if(!WIFEXITED(status) || WEXITSTATUS(status)!=0)err(1, "status");
	}

}
