#include <stdio.h>
#include <err.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/stat.h>

#define FIFO "/tmp/myfifo"

int main(int argc, char* argv[]){
//named pipe
	if(argc!=2)errx(1, "params");
	if(mkfifo(FIFO, 0666)<0)err(1, "mkfifo");

	pid_t pid=fork();
	if(pid<0)err(1, "pid");
	if(pid==0){
		int fd=open(FIFO, O_WRONLY);
		if(fd<0)err(1, "open");
		if(dup2(fd, 1)<0)err(1, "dup 1");
		close(fd);

		execlp("cat", "cat", argv[1], (char*)NULL);
		err(1, "exec");
	}

	int fd=open(FIFO, O_RDONLY);
	if(fd<0)err(1, "open read");

	char buff[1024];
	int r;
	while((r=read(fd, buff, sizeof(buff)))>0){
		if(write(1, buff, r)!=r)err(1, "write");
	}
	if(r<0)err(1, "read");

	close(fd);

	int status;
	if(waitpid(pid, &status, 0)<0)err(1, "wait");
	if(!WIFEXITED(status) || WEXITSTATUS(status)!=0)errx(1, "status");

	if(unlink(FIFO)<0)err(1, "unlink");
}