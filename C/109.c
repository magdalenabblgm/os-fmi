#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <err.h>
#include <stdlib.h>
#include <stdbool.h>




int main(int argc, char* argv[]){
	if(argc!=3)errx(1, "argc");
	int fd1=open(argv[2], O_RDONLY);
	int fd2=open(argv[3], O_RDONLY);
	if(fd1<0 || fd2<0)err(1, "open");

	off_t end=lseek(fd2, 0, SEEK_END);
	if(end<0)err(1, "lseek");
	end/=sizeof(uint32_t);
	off_t start=0;

	char word[64];
	char c;
	int i=0;

	uint32_t pos;
	int check=0;
	while(start<end){
		uint32_t mid=start+(end-start)/2;
		if(lseek(fd2, mid*sizeof(uint32_t), SEEK_SET)<0)err(1, "lseek fd2");
		if(read(fd2, &pos, sizeof(pos))!=sizeof(pos))err(1, "pos");
		if(lseek(fd1, pos+1, SEEK_SET)<0)err(1, "lseek fd1");
		i=0;
		while(read(fd1, &c, 1)==1 && c!='\n'){
			if(i>=sizeof(word)-1)errx(1, "word too long");
			word[i++]=c;
		}
		word[i]='\0';

		int cmp=strcmp(word, argv[1]);
		if(cmp==0){
			while(read(fd1, &c, 1)==1 && c!=0){
				if(write(1, &c, 1)!=1)err(1, "write");
			}
			check=1;
			break;
		}
		else if(cmp<0) start=mid+1;
		else end=mid;
	}

	if(check==0)errx(1, "could not find the word");

	close(fd1);
	close(fd2);
}