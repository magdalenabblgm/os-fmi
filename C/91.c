#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <err.h>
#include <string.h>
#include <limits.h>
#include <stdio.h>

void writeNumber(int count){
	char strcount[20];
	snprintf(strcount, sizeof(strcount), "%d ", count);
	write(1, strcount, strlen(strcount));
}

void readBuff(int fd, int writefd, int* count){
	char buff[1024];
	int r;
	char curr = '\0';
	int i = 0;
	int check=1;

	while((r = read(fd, &curr, sizeof(curr))) > 0){
		if(count && check){
			writeNumber(*count);
			(*count)++;
			check=0;
		}

		if(curr == '\n'){
			buff[i] = '\n';

			if(write(writefd, &buff, i + 1) != i + 1)
				err(1, "write buff in -");

			i = 0;
			check=1;
		}
		else{
			if(i >= sizeof(buff)-1) errx(1, "line too long");
			buff[i] = curr;
			i = i + 1;
		}
	}

	if(r<0) err(1, "read");

	if(i > 0){
		if(count && check){
			writeNumber(*count);
			(*count)++;
		}
		if(write(writefd, buff, i) != i)
			err(1, "write buff in -");
	}
}

int main(int argc, char* argv[]){
	if(argc == 1){
		readBuff(STDIN_FILENO, 1, NULL);
	}
	else{
		int fd;
		int count;
		int* number = NULL;

		if(strcmp(argv[1], "-n")==0){
			count=1;
			number=&count;
		}

		for(int i=1; i<argc; i++){
			if(strcmp(argv[i], "-n")==0) continue;

			if(strcmp(argv[i], "-")==0){
				fd=STDIN_FILENO;
			}
			else{
				fd=open(argv[i], O_RDONLY);
				if(fd<0) err(1, "open");
			}

			readBuff(fd, 1, number);

			if(fd != STDIN_FILENO) close(fd);
		}
	}
}