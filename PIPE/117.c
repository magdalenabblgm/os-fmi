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

int main(void){
	while(true){
		if(write(1, "...$ ", strlen("...$ "))<0)err(1, "write prompt");
		char buff[1024]={0};
		char curr='\0';
		int i=0;
		
		while(read(0, &curr, sizeof(curr))!=0){
			if(curr=='\n')break;
			buff[i]=curr;
			i++;
		}
		buff[i]='\0';
		if(!strcmp(buff,"exit"))break;
		
		pid_t pid=fork();
		if(pid<0)err(1, "pid");
		if(pid==0){
			execlp(buff, buff, (char*)NULL);
			err(1, "exec");
		}
		int status=0;
		if(wait(&status)<0)err(1, "wait");
		if(!WIFEXITED(status) || WEXITSTATUS(status)!=0)err(1, "status");
	}

}
