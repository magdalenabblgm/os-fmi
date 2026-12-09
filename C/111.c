#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <err.h>
#include <stdlib.h>
#include <stdbool.h>




typedef struct zapis{
	uint64_t next;
	uint8_t data[504];
} zapis;

int main(int argc, char* argv[]){

	if(argc!=2)errx(1, "argc");
	int fd=open(argv[1], O_RDWR);
	if(fd<0)err(1, "open");


	char name[]="/tmp/usedXXXXXX";
	int fd2=mkstemp(name);
	if(fd2<0)err(1, "mkstemp");

	zapis z;
	off_t size=lseek(fd, 0, SEEK_END);
	if(size<0)err(1, "lseek");
	if(size%sizeof(z)!=0)errx(1, "invalid file size");
	size=size/sizeof(z);

	uint8_t zero=0;
	for(int i=0;i<size; i++){
		if(write(fd2, &zero, sizeof(zero))!=sizeof(zero))err(1, "write zero");
	}
	if(lseek(fd2, 0, SEEK_SET)<0)err(1, "lseek");

	int r;
	uint8_t byte=1;
	uint64_t next=0;

	while(1){
		if(lseek(fd, next*sizeof(z), SEEK_SET)<0)err(1, "lseek fd");
		r=read(fd, &z, sizeof(z));
		if(r<0)err(1, "read fd");
		if(r!=sizeof(z))errx(1, "invalid record");

		if(next>=size)errx(1, "invalid next");

		if(lseek(fd2, next, SEEK_SET)<0)err(1, "lseek fd2");
		if(write(fd2, &byte, 1)!=1)err(1, "write fd2");

		if(z.next==0) break;

		next=z.next;
	}

	uint8_t curr;
	uint8_t zeros[512]={0};
	for(int i=0; i<size; i++){
		if(lseek(fd2, i, SEEK_SET)<0)err(1, "lseek fd2");
		if(read(fd2, &curr, 1)!=1) err(1, "read fd2");
		if(curr==0){
			if(lseek(fd, i*sizeof(z), SEEK_SET)<0)err(1, "lseek fd");
			if(write(fd, zeros, sizeof(zeros))!=sizeof(zeros))err(1, "write zeros");
		}
	}

	close(fd);
	close(fd2);
	unlink(name);
}