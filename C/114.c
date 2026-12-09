#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <err.h>
#include <stdlib.h>
#include <stdbool.h>

int main(int argc, char* argv[]){
	if (argc!=4)errx(1, "args");
	int fd1=open(argv[1], O_RDONLY);
	int fd2=open(argv[2], O_RDONLY);
	if(fd1<0 || fd2<0)err(1, "open");

	int count=0;
	int r;
	uint8_t type;
	while(true){
		uint8_t byte0;
		r=read(fd1, &byte0, 1);
		if(r<0)err(1, "read byte0");
		if(r==0)errx(1, "name not found");

		uint8_t len=byte0 & ((1<<7) -1);
		type= byte0 & (1<<7);

		char* name=malloc(len+1);
		if(name==NULL)err(1, "malloc");

		if(read(fd1, name, len)!=len) err(1, "read name");
		name[len]='\0';

		if (strcmp(name, argv[3])==0){
			free(name);
			break;
		}

		free(name);
		count++;
	}

	if (lseek(fd2, count*sizeof(int32_t), SEEK_SET)<0)err(1,"lseek");
	int32_t value;
	if(read(fd2, &value, sizeof(value))!=sizeof(value))err(1, "read fd2");

	char buff[64];
	if(type!=0){
		float f;
		memcpy(&f, &value, sizeof(f));
		snprintf(buff, sizeof(buff), "%.3f\n", f);
	}
	else{
		snprintf(buff, sizeof(buff), "%d\n", value);
	}

	write(STDOUT_FILENO, buff, strlen(buff));

	close(fd1);
	close(fd2);
}