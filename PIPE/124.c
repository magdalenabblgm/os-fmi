#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <stdint.h>
#include <string.h>
#include <err.h>

typedef struct els{
	uint8_t name[8];
	uint32_t offset;
	uint32_t len;
}els;

int main(int argc, char* argv[]){
	if(argc!=2)errx(1, "params");

	int fd=open(argv[1], O_RDONLY);
	if(fd<0)err(1, "open");

	els e;
	int size=0;
	uint16_t result=0;

	int fd_pipe[8][2];
	pid_t pids[8];

	ssize_t r;
	while((r=read(fd, &e, sizeof(e)))>0){
		if(r!=sizeof(e))errx(1, "invalid record");
		if(size>=8)errx(1, "too many records");

		if (pipe(fd_pipe[size]) < 0)err(1, "pipe");
		pid_t pid = fork();
		if (pid < 0)err(1, "fork");
		if (pid == 0)
		{
			close(fd_pipe[size][0]);
			close(fd);

			char filename[9];
			memcpy(filename, e.name, 8);
			filename[8]='\0';

			int currfd=open(filename, O_RDONLY);
			if(currfd<0)err(1, "open file");

    			if(lseek(currfd, e.offset*sizeof(uint16_t), SEEK_SET)<0)err(1, "lseek");

			uint16_t sum=0;
			uint16_t currb;
			for(uint32_t i=0;i<e.len;i++){
				if(read(currfd, &currb, sizeof(currb))!=sizeof(currb))err(1, "read curr byte");
				sum=sum^currb;
			}

			if(write(fd_pipe[size][1], &sum, sizeof(sum))!=sizeof(sum))err(1, "write pipe");

			close(fd_pipe[size][1]);
			close(currfd);
			_exit(0);
		}
		close(fd_pipe[size][1]);
		pids[size]=pid;
		size++;
	}
	if(r<0)err(1, "read");

	close(fd);

	for(int i=0;i<size;i++){
		uint16_t curr_sum;
		if(read(fd_pipe[i][0], &curr_sum, sizeof(curr_sum))!=sizeof(curr_sum))err(1, "read pipe");
		close(fd_pipe[i][0]);
		result=result^curr_sum;
	}

	for(int i=0;i<size;i++){
		int status=0;
		if(waitpid(pids[i], &status, 0)<0)err(1, "wait");
		if(!WIFEXITED(status) || WEXITSTATUS(status)!=0)errx(1, "status");
	}

	printf("%u\n", result);
}