#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <err.h>
#include <stdlib.h>
#include <stdbool.h>



typedef struct header{
	uint32_t magic;
	uint32_t count;
	uint64_t size;
}header;

int main(int argc, char* argv[]){
	if (argc!=3)errx(1, "argc");
	int fd1=open(argv[1], O_RDONLY);
	int fd2=open(argv[2], O_CREAT|O_WRONLY|O_TRUNC,0766);
	if(fd1<0 || fd2<0)err(1, "open");

	header h;
	if(read(fd1, &h, sizeof(h))!=sizeof(h)) err(1, "read header");
	if (h.magic!=0x21494D46) errx(1, "magic");

	int r;
	uint8_t byte;
	uint64_t written=0;

	while(true){
		if((r=read(fd1,&byte, 1 ))==0) break;
		if(r<0)err(1, "read fd1");

		uint8_t n=byte & ((1<<7) -1);
		if(byte & (1<<7)){
			if(read(fd1, &byte, 1)!=1)err(1, "read next byte");
			for(int i=0;i<n+1;i++){
				if(write(fd2, &byte, 1)!=1)err(1, "write");
				written++;
			}
		}
		else{
			for(int i=0;i<n+1;i++){ 
				if(read(fd1, &byte, 1)!=1)err(1, "read data");
				if(write(fd2, &byte, 1)!=1)err(1, "write"); 
				written++;
			}
		}
	}

	if(written!=h.size)errx(1, "invalid decoded size");

	close(fd1);
	close(fd2);
}