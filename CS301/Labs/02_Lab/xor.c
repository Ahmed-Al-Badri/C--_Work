#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>


#define BUFFER 5000
#define OPTIONS "k:"

int encrypt(char *data, char *end_data, char info[], int * loca, int * size);

int encrypt(char * data, char *end_data, char info[], int * loca, int * size){
    if (data != end_data){
	data[0] = (char)(data[0] ^ info[(*loca)%(*size)]);
	(*loca)+= 1;
	return 1 + encrypt(data+1, end_data, info, loca, size);
    }
    return 0;
}


int main(int argc, char * argv[]){
    char data[BUFFER] = {'\0'};
    char encrypt_key[BUFFER] = "Xerographic";
    char buf[BUFFER] = {'\0'};
    int size = 0;
    int size_temp = 0;
    int data_size = 0;
    int location = 0;

    {
	int opt;
	while((opt = getopt(argc,argv,OPTIONS)) != -1){
	    switch(opt){
		case 'k':
		    if (!strcpy(encrypt_key, optarg)){
			perror("Error With the k string");
			exit(EXIT_FAILURE);
		    }
		    break;
		default:
		    perror("Incorrect Case");
		    exit(EXIT_FAILURE);
		    break;
	    }
	}
    }

    //data_size = read(0, data, sizeof(char)*BUFFER);
    size = strlen(encrypt_key);
    while ((size_temp = read(0, data, sizeof(char) * BUFFER)) != 0){
	data_size= size_temp;	
	for (size_temp = 0; size_temp < data_size; size_temp++){
	    data[size_temp] = data[size_temp] ^ encrypt_key[location % size];
	    location+= 1;
	}
	data[data_size] = '\0';
	//encrypt(&data[0], &data[data_size], encrypt_key, &location, &size);
	//strcat(data, buf); 
	if (!write(1, data, sizeof(char)*(data_size))){
	    perror("Error while writing output");
	    exit(EXIT_FAILURE);
	}
	size_temp = 0;
    //printf("%s", data);
    }
   

    return EXIT_SUCCESS;
}
