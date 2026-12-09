#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <err.h>
#include <stdlib.h>
#include <stdbool.h>


int main(int argc, char* argv[]){
	if(argc!=3)errx(1, "argc");
	int fd1=open(argv[1], O_RDONLY);
	int fd2=open(argv[2], O_CREAT|O_WRONLY|O_TRUNC, 0766);
	if(fd1<0 || fd2<0)err(1, "open");

	int r;
	while(true){
		uint8_t sum=0;
		uint8_t b1;
		r=read(fd1, &b1, 1);
		if(r==0)break;
		if(r!=1)err(1, "read");
		if(b1!=0x55)continue;
		sum^=b1;

		uint8_t b2;
		if(read(fd1, &b2, 1)!=1)err(1, "read");
		sum^=b2;

		if(b2<3)errx(1, "invalid packet size");
		uint8_t n=b2-3;

		uint8_t* buff=malloc(n);
		if(buff==NULL)err(1, "malloc");

		uint8_t byte;
		for(int i=0;i<n;i++){
			if(read(fd1, &byte, 1)!=1)err(1, "read");
			sum^=byte;
			buff[i]=byte;
		}

		if(read(fd1, &byte, 1)!=1)err(1, "read");
		if(byte==sum){
			if(write(fd2, &b1, 1)!=1)err(1, "write");
			if(write(fd2, &b2, 1)!=1)err(1, "write");
			if(write(fd2, buff, n)!=n)err(1, "write");
		} 
		free(buff);
	}

	close(fd1);
	close(fd2);
}