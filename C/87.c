#include <stdint.h>
#include <fcntl.h>
#include <err.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char* argv[]){
	if (argc != 4) errx(1, "params");
	uint32_t arr[2];
	int fd1 = open(argv[1], O_RDONLY);
	int fd2 = open(argv[2], O_RDONLY);
	int fd3 = open(argv[3], O_CREAT|O_WRONLY|O_TRUNC, 0766);
	if (fd1<0 || fd2<0 || fd3<0) err(1, "open");
	int r;
	off_t size=lseek(fd2, 0, SEEK_END);
	if (size<0) err(1, "lseek");
	while ((r=read(fd1, &arr, sizeof(arr)))!=0){
		if (r<0) err(1, "read f1");
		if (r!=sizeof(arr))errx(1, "invalid input size");
		uint32_t c;
		if (arr[0] > size/sizeof(uint32_t) || arr[1] > size/sizeof(uint32_t)-arr[0]) errx(1, "file size");
		if(lseek(fd2, arr[0]*sizeof(uint32_t), SEEK_SET)<0)err(1, "lseek");
		for (uint32_t i=0; i<arr[1]; i++){
			if(read(fd2, &c, sizeof(c))!=sizeof(c)) err(1, "read fd2");
			if(write(fd3, &c, sizeof(c))!=sizeof(c))err(1, "write in f3");
		}
	} 

	close(fd1);
	close(fd2);
	close(fd3);
}