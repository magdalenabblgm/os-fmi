#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <stdint.h>
#include <err.h>

int to_c[3][2];
int to_p[3][2];

void accept_byte(uint8_t byte){
	uint8_t accept;
	for(int i=0; i<3;i++){
		if(write(to_c[i][1], &byte, 1)!=1)err(1, "write");
		if(read(to_p[i][0], &accept, 1)!=1)errx(1, "child did not respond");
		if(accept!=0x01)errx(1, "program couldnt read byte");
	}
}

void send_first_byte(uint8_t byte){
	if(byte==0x00 || byte==0x55 || byte==0x7D || byte==0xFF){
		uint8_t escaped=byte^0x20;
		accept_byte(0x7D);
		accept_byte(escaped);
	}
	else{
		accept_byte(byte);
	}
}

int main(int argc, char* argv[]){
	if (argc!=4)errx(1, "params");

	pid_t pids[3];

	for(int i=0;i<3;i++){
		if(pipe(to_c[i])<0)err(1, "pipe c");
		if(pipe(to_p[i])<0)err(1, "pipe p");
	}

	for(int i=0; i<3;i++){
		pid_t curr_pid=fork();
		if(curr_pid<0)err(1, "pid");
		if(curr_pid==0){
			for(int j=0;j<3;j++){
				if(i==j)continue;
				close(to_p[j][0]);
				close(to_p[j][1]);
				close(to_c[j][1]);
				close(to_c[j][0]);
			}
			close(to_p[i][0]);
			close(to_c[i][1]);

			if(dup2(to_p[i][1], 1)<0)err(1, "dup 1");
			if(dup2(to_c[i][0], 0)<0)err(1, "dup 0");
			close(to_c[i][0]);
			close(to_p[i][1]);

			execlp(argv[i+1], argv[i+1], (char*)NULL);
			err(1, "exec");
		}
		pids[i]=curr_pid;
	}

	for(int j=0;j<3;j++){
		close(to_p[j][1]);
		close(to_c[j][0]);
	}

	uint8_t prev;
	uint8_t curr;

	ssize_t r=read(0, &prev, sizeof(prev));
	if(r<0)err(1, "read");

	if(r==1){
		send_first_byte(prev);

		while((r=read(0, &curr, sizeof(curr)))==sizeof(curr)){
			if(prev==curr && prev!=0x00 && prev!=0x55 && prev!=0x7D && prev!=0xFF){
				accept_byte(0x55);
				accept_byte(curr);
			}
			else if(curr==0x00 || curr==0x55 || curr==0x7D || curr==0xFF){
				uint8_t byte=curr^0x20;
				accept_byte(0x7D);
				accept_byte(byte);
			}
			else{
				accept_byte(curr);
			}
			prev=curr;
		}
		if(r<0)err(1, "read");
	}

	for(int i=0;i<3;i++){
		close(to_c[i][1]);
		close(to_p[i][0]);
	}

	for(int i=0;i<3;i++){
		int status=0;
		if(waitpid(pids[i], &status, 0)<0)err(1, "wait");
		if(!WIFEXITED(status) || WEXITSTATUS(status)!=0)errx(1, "status");
	}
}