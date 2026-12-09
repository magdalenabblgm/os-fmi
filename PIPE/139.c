

int main(int argc, char* argv[]){
	if(argc!=2)err(1, "argc");
	// tar -cf argv[i].tar argv[i]
	// cat .tar

	// write->read

	char archive[20]={0};
	strcpy(archive, argv[1]);
	archive[strlen(argv[1])]='.';
	archive[strlen(argv[1])+1]='t';
	archive[strlen(argv[1])+2]='a';
	archive[strlen(argv[1])+3]='r';
	archive[strlen(argv[1])+4]='\0';

	pid_t tar_pid = fork();
	if(tar_pid<0)err(1, "tar");
	if(tar_pid==0){
		execlp("tar", "tar", "-cf", archive, argv[1], NULL);
		err(1, "exec");
	}

	int fd[2];
	if(pipe(fd)<0)err(1, "pipe");
	pid_t cat_pid=fork();
	if(cat_pid<0)err(1, "fork");	
	if(cat_pid==0){
		close(fd[0]);
		if(dup2(fd[1], 1)<0)err(1, "dup");
		close(fd[1]);

		execlp("cat", "cat", archive, NULL);
		err(1, "cat exec");
	}
	close(fd[1]);
	
	int r;
	char c;
	uint8_t sum;
	while((r=read(fd[0], &c, 1))!=0){
		if(r!=1) err(1, "read");
		sum^=c;	
	}
	close(fd[0]);
	char buff[3];
	snprintf(buff, sizeof(buff), "%02x", sum);
	write(1, &buff, 3);
}

