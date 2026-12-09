#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <err.h>
#include <string.h>
#include <limits.h>

int main(int argc, char* argv[]){
	if(argc!=3)errx(1, "params");
	int fd1  = open(argv[1], O_RDONLY);
	int fd2 = open(argv[2], O_CREAT|O_WRONLY|O_TRUNC, 0766);
	if(fd1<0 || fd2<0)err(1, "open");
	int r;
	uint8_t b;
	while((r=read(fd1, &b, sizeof(b)))!=0){
		if(r<0)err(1, "read f1");
		if(r!=sizeof(b))errx(1, "invalid read f1");
		uint16_t byte = 0;
		for(int i=0; i<8; i++){
			if(b & (1<<i)){
				byte |= (1<<(2*i)); 
			}
			else{
				byte |= 1<<(2*(i+1));
			}
		}
		if(write(fd2, &byte, sizeof(byte))!=sizeof(byte))err(1, "write in f2");
	}

	close(fd1);
	close(fd2);
}