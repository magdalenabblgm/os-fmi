#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <stdbool.h>
#include <err.h>

int main(int argc, char* argv[]){
	if(argc!=3)errx(1, "params");

	int n=atoi(argv[1]);
	int w=atoi(argv[2]);
	if(n<=0 || w<0)errx(1, "invalid arguments");

	char arr[3][4]={
		"tic","tac","toe"
	};
	int to_c[n][2];
	int to_p[n][2];
	pid_t pids[n];

	for(int i=0;i<n;i++){
		if(pipe(to_c[i])<0)err(1, "c pipe");
		if(pipe(to_p[i])<0)err(1, "p pipe");
	}

	for(int i=0;i<n;i++){
		pid_t pid=fork();
		if(pid<0)err(1, "pid");
		if(pid==0){
			for(int j=0;j<n;j++){
				close(to_c[j][1]);
				close(to_p[j][0]);

				if(j!=i){
					close(to_c[j][0]);
					close(to_p[j][1]);
				}
			}

			int curr_count;
			while(true){
				if(read(to_c[i][0], &curr_count, sizeof(curr_count))!=sizeof(curr_count))_exit(0);
				if(curr_count==-1)_exit(0);

				write(1, arr[curr_count%3], 3);
				curr_count++;
				if(write(to_p[i][1], &curr_count, sizeof(curr_count))!=sizeof(curr_count))_exit(1);
			}
		}
		pids[i]=pid;
	}

	for(int i=0;i<n;i++){
		close(to_c[i][0]);
		close(to_p[i][1]);
	}

	int count=0;

	for(int j=0;j<w;j++){
		int process=j % (n+1);
		if(process==0){
			write(1, arr[count%3], 3);
			count++;
		}
		else{
			int child=process-1;
			if(write(to_c[child][1], &count, sizeof(count))!=sizeof(count))err(1, "write");
			if(read(to_p[child][0], &count, sizeof(count))!=sizeof(count))err(1, "read");
		}
	}

	for(int i=0;i<n;i++){
		int stop=-1;
		if(write(to_c[i][1], &stop, sizeof(stop))!=sizeof(stop))err(1, "stop");
		close(to_c[i][1]);
		close(to_p[i][0]);
	}

	for(int i=0;i<n;i++){
		int status=0;
		if(waitpid(pids[i], &status, 0)<0)err(1, "wait");
		if(!WIFEXITED(status) || WEXITSTATUS(status)!=0)errx(1, "status");
	}

}