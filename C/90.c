#include <stdint.h>
#include <fcntl.h>
#include <err.h>
#include <unistd.h>

typedef struct patch{
	uint16_t pos;
	uint8_t old;
	uint8_t new;
}patch;

int main(int argc, char* argv[]){
	if (argc != 4) errx(1, "params");

	int fd1 = open(argv[1], O_RDONLY);
	int fd2 = open(argv[2], O_RDONLY);
	int fd3 = open(argv[3], O_CREAT|O_WRONLY|O_TRUNC, 0766);

	if (fd1<0 || fd2<0 || fd3<0) err(1, "open");

	int size1 = lseek(fd1, 0, SEEK_END);
	int size2 = lseek(fd2, 0, SEEK_END);
	if (size1<0 || size2<0) err(1, "lseek");
	if (size1 != size2) errx(1, "sizes");

	if(lseek(fd1, 0, SEEK_SET)<0)err(1, "lseek f1");
	if(lseek(fd2, 0, SEEK_SET)<0) err(1, "lseek f2");

	uint8_t byte;
	uint8_t byte2;
	int count = 0;
	int r;

	while((r=read(fd1, &byte, sizeof(byte)))!=0){
		if (r<0) err(1, "read f1");
		if(read(fd2, &byte2, sizeof(byte2))!= sizeof(byte2)) err(1, "read f2");

		if (byte != byte2){
			patch p;
			p.pos = count;
			p.old = byte;
			p.new = byte2;
			if(write(fd3, &p, sizeof(p))!=sizeof(p))err(1, "write in patch");			
		}
		count = count +1;
	}

	close(fd1);
	close(fd2);
	close(fd3);
}