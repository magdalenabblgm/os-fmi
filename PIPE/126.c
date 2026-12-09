#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <err.h>


int main(int argc, char* argv[]){
	
	
	int p1[2];
	int p2[2];
	if(pipe(p1)<0)err(1, "pipe");
	if(pipe(p2)<0)err(1, "pipe");
	pid_t pid=fork();
	if(pid<0)err(1, "pid");
	if(pid==0){
		close(p1[1]);//child reads (waits) for parent (p1[0]) 
		close(p2[0]);//child writes to parent (p2[1]);
		
		int x;
		for(int i=0;i<atoi(argv[1]);i++){
			read(p1[0], &x, sizeof(x)); // child waits here
			write(1, "Child: dong\n", sizeof("Child: dong\n"));
			write(p2[1], &x, sizeof(x));
		}	
		close(p1[0]);
		close(p2[1]);
	}
	else{
		close(p2[1]); // parent waits for child (p2[0])
		close(p1[0]); // parent writes to child (p1[1])
		int x=0;
		for(int i=0;i<atoi(argv[1]);i++){
			// parent is first
			write(p1[1], &x, sizeof(x));
			write(1, "parent: Ping\n", sizeof("parent: Ping\n"));
			read(p2[0], &x, sizeof(x)); // parent waits here
			sleep(3);
		}
		close(p2[0]);
		close(p1[1]);

		int status=0;
		if(wait(&status)<0)err(1, "wait");
		if(!WIFEXITED(status) || WEXITSTATUS(status)!=0)err(1,"status");
	}

}
