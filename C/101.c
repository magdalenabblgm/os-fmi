#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <err.h>
#include <string.h>
#include <limits.h>

int main(int argc, char*  argv[]){
	if (argc!=4)errx(1, "params");
	int fd1 = open(argv[1], O_RDONLY);
	int fd2 = open(argv[2], O_RDONLY);
	int fd3 = open(argv[3], O_CREAT|O_WRONLY|O_TRUNC,0766);
	if(fd1<0 || fd2<0 || fd3<0) err(1, "open");
	uint8_t b1;
	uint16_t b2;
	int r;

	off_t size1 = lseek(fd1,0,SEEK_END);
	off_t size2 = lseek(fd2,0,SEEK_END);
	if(size1<0 || size2<0)err(1, "lseek");
	if(lseek(fd1, 0, SEEK_SET)<0)err(1, "lseek f1");
	if(lseek(fd2, 0, SEEK_SET)<0)err(1, "lseek f2");
	if(size1*8*sizeof(uint16_t)!=size2)errx(1, "sizes");	

	while((r=read(fd1, &b1, sizeof(b1)))!=0){
		if(r<0)err(1, "read f1");
		if(r!=sizeof(b1))errx(1, "invalid read f1");
		for(int i=0; i<8; i++){
			if(read(fd2, &b2, sizeof(b2))!=sizeof(b2))err(1, "read f2");
			if(b1 & (1<<i)){
				if(write(fd3, &b2, sizeof(b2))!=sizeof(b2))err(1, "write f3");
			}
		}
	}
	close(fd1);
	close(fd2);
	close(fd3);
}