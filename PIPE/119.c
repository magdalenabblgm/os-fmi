#include <stdio.h>
#include <err.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>


int main(int argc, char* argv[]){

	if(argc>2)errx(1, "params");
	char command[5]={0};
	if(argc==1) strcpy(command,"echo");
	if(argc==2 && strlen(argv[1])>4)errx(1, "strlen");
	else if(argc==2) strcpy(command,argv[1]);

	char buff[100][5]={0};
	char c;
	int i=0;
	int j=0;
	int r;
	while((r=read(0, &c, sizeof(c)))!=0){
		if(r<0)err(1, "read");
		if(c=='\n' || c==' '){
			if(j>0){
				buff[i][j]='\0';
				i++;
				j=0;
				if(i>=100)errx(1, "too many words");
			}
			continue;
		}
		if(j>=4)errx(1, "words should have <= size 4");
		buff[i][j]=c;
		j++;
	}
	if(j>0){
		buff[i][j]='\0';
		i++;
	}

	int size=i;
	for(i=0;i<size; i++){
		pid_t pid=fork();
		if(pid<0)err(1, "pid");
		if(pid==0){
			execlp(command, command, buff[i], (char*)NULL);
			err(1, "exec");
		}		
		int status=0;
		if(waitpid(pid, &status, 0)<0)err(1, "wait");
		if(!WIFEXITED(status) || WEXITSTATUS(status)!=0)errx(1, "status");
	}

}