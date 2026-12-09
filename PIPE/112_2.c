#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <err.h>

#define FIFO "/tmp/myfifo"
int main(int argc, char* argv[]){
	int fd = open(FIFO, O_RDONLY);
	if(fd<0)err(1, "open");
	if(dup2(fd, 0)<0)err(1, "dup");
	close(fd);
	execlp(argv[1], argv[1], (char*)NULL);
	err(1, "exec");
}
