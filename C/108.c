#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <err.h>
#include <stdlib.h>


int main(int argc,char* argv[]){
	if(argc!=3)errx(1, "params");
	int fd1 = open(argv[1], O_RDONLY);
	int fd2 = open(argv[2], O_CREAT|O_WRONLY|O_TRUNC, 0766);
	if(fd1<0 || fd2<0) err(1, "open");

	int r;
	int checksum;
	off_t size = lseek(fd1, 0, SEEK_END);
	if(size<0)err(1, "lseek");

	for(off_t i=0; i<size; ){
		if(lseek(fd1, i, SEEK_SET)<0)err(1, "lseek");
		uint8_t b1;
		checksum = 0;
		if(read(fd1, &b1, sizeof(b1))!=sizeof(b1))err(1, "read byte");
		checksum ^= b1;

		uint8_t b2;
		if(read(fd1, &b2, sizeof(b2))!=sizeof(b2)) err(1, "read byte"); 	
		checksum ^= b2;

		if(b2<4 || i+b2>size)errx(1, "invalid record size");

		uint8_t* data = malloc(b2-4);
		if(data == NULL)err(1, "malloc");

		if(read(fd1, data, b2-4)!=(b2-4))err(1,"data");

		for(int j=0; j<b2-4; j++){
			checksum ^= data[j];
		}

		uint8_t bn;
		if(read(fd1, &bn, sizeof(bn))!=sizeof(bn)) err(1, "read byte");       

		if(checksum == bn){
			if(write(fd2, &b1, sizeof(b1))!=sizeof(b1))err(1, "write b1");
			if(write(fd2, &b2, sizeof(b2))!=sizeof(b2))err(1, "write b2");
			if(write(fd2, data, b2-4)!=(b2-4))err(1, "write data");
			if(write(fd2, &bn, sizeof(bn))!=sizeof(bn))err(1, "write bn");
		}

		free(data);
		i = i + b2;
	}

	close(fd1);
	close(fd2);
}