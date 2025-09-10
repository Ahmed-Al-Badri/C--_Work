#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define BUFFER 5000
#define OPTIONS "eds:"

int move_alp(char *, int);
int hold =0;
int move_alp(char * data, int move){
    if (data[0] != '\0'){	
	if (data[0] >= 32 && data[0] <= 126){
	    hold = (int)data[0];
	    hold +=move;
	    if (hold < 32){
		hold = 127 - (32 - hold);
	    }
	    if (hold > 126){
		hold = 31 + (hold - 126);
	    }
	    data[0] = hold;
	}	
	//data[0] = data[0] + move;
	return 1 + move_alp(data+1, move);
    }
    return 0;
}

int main(int argc, char * argv[]){
    int encr = 3;
    int encript = 1;
    char data[BUFFER] = {'\0'};
    char buf[BUFFER] = {'\0'};

    {
	int opt;
	while ((opt = getopt(argc, argv, OPTIONS)) != -1){
	    switch (opt){
		case 'e':
		    encript = 1;
		    break;
		case 'd':
		    encript = 0;
		    break;
		case 's':
		    encr = atoi(optarg);
		    if (encr < 0 || encr > 95){
			perror("Characters shift are more or less than 0 and 95");
			exit(EXIT_FAILURE);
		    }
		    break;
		default:
		    perror("Unkown Command, Exit failure");
		    exit(EXIT_FAILURE);
	    }
	}
    }

    if (encript == 0){
	encr *= -1;
    }

    while (fgets(buf, sizeof(char)*BUFFER, stdin)){
	move_alp(&buf[0], encr);
	printf("%s",buf);
    }

    

    //move_alp(&data[0], encr);
    //fprintf(stdout, "%s", data);
    //fflush(stdout);

    return EXIT_SUCCESS;
}
