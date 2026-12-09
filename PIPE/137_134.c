
int main(int argc, char* argv[]){
	if(argc<3 || argc>18) err(1, "argc");
	int fd[2];
	if(pipe(fd)<0)err(1, "pipe");
	pid_t pid=fork();
	if(pid<0)err(1, "pid");
	if(pid==0){
		close(fd[0]);
		if(dup2(fd[1], 1)<0)err(1, "dup");
		close(fd[1]);
		
		execlp(argv[1], argv[1], NULL);
		err(1, "exec");
	}
	close(fd[1]);
	uint8_t buff[64];
	int r;
	int check=0;
	while(true){
		for(int i=2;i<argc;i++){
			if((r=read(fd[0], &buff, 64))!=64 && r!=0) err(1, "r");
			if(r==0){
				check=1;
				break;
			}
			int fd2=open(argv[i], O_WRONLY);
			if(fd2<0)err(1, "open");
			if(lseek(fd2, 0, SEEK_END)<0)err(1, "lseek");
			if(write(fd2, &buff, 64)!=64)err(1, "write");
			close(fd2);
		
		}
		if(check==1)break;
	}
	close(fd[0]);
	int status=0;
	if(wait(&status)<0)err(1 ,"status");
	if(!WIFEXITED(status) || WEXITSTATUS(status)!=0)err(1, "wait");
}



