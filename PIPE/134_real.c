
int main(int argc, char* argv[]){
	if(argc!=3)err(1, "argc");
	char words[3][4]={"tic", "tac", "toe"};
	// nc=argv[1]
	int nc=atoi(argv[1]);
	int wc=atoi(argv[2]);
	int count=0;

	int check=0;
	while(count<wc){
		//int to_p[nc][2];
		int to_c[nc][2];
		int to_p[nc][2];
		for(int i=0;i<nc;i++){
			if(pipe(to_c[i])<0)err(1, "pipe");
			if(pipe(to_p[i])<0)err(1, "top");

			pid_t pid=fork();
			if(pid<0)err(1, "fork")	;
			if(pid==0){
				close(to_p[i][0]);
				close(to_c[i][1]);
				int curr_c;
				if(read(to_c[0], &curr_c, 4 )!=4)err(1, "raed");
				//words[curr_c%3];
				if(curr_c==-1){
					check=1;
					break;
				}
				write(1, &words[curr_c%3], sizeof(words[curr_c%3]));
				curr_c++;
				if(write(to_p[i][1], &curr_c, 4)<0)err(1, "write");
				
			}
			if(check==1)break;
		
			close(to_c[i][0]);
			close(to_p[i][1]);
		
		
			for(int i=0;i<nc;i++){
			
				write(1, &words[count%3], 4); 
				count++;
				if(write(to_c[i][1], &count, 4)!=4)err(1, "write");
				if(read(to_p[i][0], &count, 4)<0)err(1, "read");	
			}
		{	
		int finish=-1;
		write(to_c[1],&finish, 4 );

	for(int i=0;i<nc;i++){
		int status=0;
		if(wait(&status)<0)err(1, "sttaus");
		if(!WIFEXITED(status)|| WEXITSTATUS(status)!=0)err(1, "wait");
	}


}
