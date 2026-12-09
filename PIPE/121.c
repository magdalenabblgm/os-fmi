#include <stdio.h>
#include <err.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>

int main(int argc, char* argv[]){
	if(argc<3)errx(1, "params");

	char* params[argc-1];
	for(int i=2; i<argc;i++){
		params[i-2]=argv[i];
	}
	params[argc-2]=NULL;

	int tolerance=atoi(argv[1]);
	if(tolerance<0 || tolerance>9)errx(1, "tolerance");

	int log_fd=open("run.log", O_CREAT|O_WRONLY|O_TRUNC, 0766);
	if(log_fd<0)err(1, "open log");

	int count=0;
	while(true){
		time_t start=time(NULL);

		pid_t pid=fork();
		if(pid<0)err(1, "fork");

		if(pid==0){
			execvp(argv[2], params);
			err(1, "exec");
		}

		int status;
		if(waitpid(pid, &status, 0)<0)err(1, "wait");

		time_t end=time(NULL);
		int exit_code=1;

		if(WIFEXITED(status)){
			exit_code=WEXITSTATUS(status);
		}

		if(exit_code!=0 && end-start<tolerance) count++;
		else count=0;

		if(dprintf(log_fd, "start: %ld end: %ld exit: %d\n",
			(long)start, (long)end, exit_code)<0)err(1, "write log");

		if(count==2) break;
	}

	close(log_fd);
}