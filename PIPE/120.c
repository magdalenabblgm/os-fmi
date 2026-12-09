#include <stdio.h>
#include <err.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/stat.h>

//  find .. -type f -printf '%T@ %p\n' | sort -nr | head -n 1|cut -d' ' -f2
int main(int argc, char* argv[]){
	char* commands[100][100]={
		{"find", argv[1], "-type", "f", "-printf" , "%T@ %p\n", NULL},
		{"sort", "-nr", NULL},
		{"head", "-n", "1", NULL},
		{"cut", "-d"," ","-f2", NULL}
	};
	// write->read|write->...

	int read_fd=-1;
	int size=4;
	for(int i=0;i<size;i++){
		int fd[2];
		if(pipe(fd)<0)err(1, "pipe");
		pid_t pid=fork();
		if(pid<0)err(1, "fork");
		if(pid==0){
			if(i!=0){
				if(dup2(read_fd, 0)<0)err(1, "dup 0");
				close(read_fd);
			}
			if(i!=size-1){
				close(fd[0]);
				if(dup2(fd[1],1)<0)err(1, "dup 1");
				close(fd[1]);
			}
			execvp(commands[i][0], commands[i]);
			err(1, "exec");
		}

		if(i!=0) close(read_fd);
		if(i!=size-1){
			read_fd=fd[0];
			close(fd[1]);
		}
		
	}


}
