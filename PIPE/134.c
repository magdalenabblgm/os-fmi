

int main(int argc, char* argv[]){
	if (argc<3 || argc>18)err(1, "params");
	int consumers=argc-2;
	int p[2];
	
	if(pipe(p)<0)err(1, "pipe");
	pid_t pid=fork();
	if(pid<0)err(1, "pid");
	if(pid==0){
		close(p[0]);
		if(dup2(p[1], 1)<0)err(1, "dup 1");
		close(p[1]);

		execlp(argv[1], argv[1], (char*)NULL);
		err(1, "exec");
	}
	close(p[1]);
	uint8_t packets[64];
	int r;
	int  i=0;
	while((r=read(p[0], &packets, 64))!=0){
		if(r!=64)err(1, "r");
		if(i==consumers) i=0;
		int fd=open(argv[i+2], O_WRONLY);
		if(lseek(fd, 0, SEEK_END)<0)err(1, "lseek");
		if(write(fd, &packets, 64)!=64)err(1, "write");
		i++;
		close(fd);
	}
	close(p[0]);
	
	int status=0;
	if(wait(&satus)<0)err(1, "status");
	if(!WIFEXITED(status) || WEXITSTATUS(status)!=0)err(1, "wait");
}

