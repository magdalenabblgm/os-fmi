
int main(int argc, char* argv[]){
	
	//int w_1[4][2];
	int w_0[4][2];
	int to_dr[2];
	
	uint8_t gas[16];
	uint8_t speed[4][16];
	uint8_t I[16]; 
	
	uint16_t new_I=0;
	uint16_t real_speed=0;
	uint16_t real_gas=0;
	while(true){
		if(pipe(to_dr)<0)err(1, "driver pipe");
		pid_t curr=fork();
		if(curr<0)err(1, "pid");
		if(curr==0){
			close(to_dr[0]);
			if(dup2(to_dr[1], 1)<0)err(1, "dup dr");
			execlp("fake_driver", "fake_driver", NULL);
			err(1, "exec");
		}
		close(to_dr[1]);
		if(read(to_dr[0], &gas, 16)!=16)err(1, "read");
		close(to_dr[0]);		
	
		for(int i=0;i<4;i++){
			if(pipe(w_0[i])<0)err(1, "pipw");
			pid_t pid=fork();
			if(pid<0)err(1, "pid");
			if(pid==0){
				close(w_0[i][0]);
				if(dup2(w_0[i][1], 1)<0)err(1, "dup");
				close(w_0[i][1]);
			
				execlp("fake_wheel", "fake_wheel", NULL);
				err(1, "exec");
			}
			//close(w_0[i][1]);
			if(read(w_0[i][0], &speed[i], 16)!=16)err(1, "read");
			close(w_0[i][0]);

			uint16_t new_speed=0;
			new_speed=(speed[i][2]<<8) || speed[i][3];
			real_speed+=new_speed;
		}
		new_I=(I[8]>>8) || I[9];
		real_speed/=4;	
		real_gas=(gas[2]<<8) || gas[3];
		if(real_speed<real_gas) new_I++;
		else if(real_speed>real_gas) new_I--;
		
		uint16_t left=((1<<8) -1) << 8;
		I[8]=new_I && left;
		I[9]=left - new_I;
		
		for(int i=0;i<4;i++){
			 write(w_0[i][1], I, 16);
			close(w_0[I][1]);
		}
	}
	

}


