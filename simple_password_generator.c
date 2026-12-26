#include <stdio.h>
#include <stdlib.h>

#include <string.h>

#include <unistd.h>
#include <time.h>

void gen_passwd(unsigned int length, char * charset){
	if(length == 0){
		printf("length cannot be zero (string error likley occured)\n");
		return;
	}
	
	struct timespec ts;
	
	timespec_get(&ts, TIME_UTC);

	unsigned int seed = (unsigned int)(ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
	
	//could make faster by flushing a buffer then printing out
	if(charset == NULL){
		for(int i = 0; i<length; ++i){
			// Combine seconds and milliseconds into an unsigned int seed
			srand(seed+i);
			printf("%c", rand()%(122-33)+33);
		}
		printf("\n");
		return;
	}

	unsigned int s_len = strlen(charset);
	for(int i = 0; i<length; ++i){
		srand(seed + i);
		printf("%c", charset[rand()%s_len]);
	}
	printf("\n");
	return;
}

int main(int argc, char ** argv){
	if(argc == 1){
		printf("%s [length] [charset]\n\tcharset : an unquoted string that is used to generate the password repeat chars are allowed but its not recomeneded that you use chars that dont play niceley with password forms -> \" \' <- most sites have sql injection protection and it makes these strings not suitable for password making\n", argv[0]);
		return 1;
	}
	
	if(argc > 2){
		gen_passwd(atoi(argv[1]), argv[2]);
		return 0;
	}

	printf("%d", atoi(argv[1]));

	gen_passwd(atoi(argv[1]), NULL);
	
	return 0;
}
