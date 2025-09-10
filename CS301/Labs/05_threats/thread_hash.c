#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
#include <crypt.h>

#include "thread_hash.h"


#define BUF 10000

int verbose = 0;
int nice_ = 0;

struct base {
    int dic_size;
    char ** dic_;
    int hash_size;
    char *** hash_;
    int done;
    int output;
    pthread_mutex_t * mutex;
};

struct thd {
    int des;
    int nt;
    int md5;
    int sha256;
    int sha512;
    int yescrypt;
    int gost_yescrypt;
    int bcrypt;
    int algoritm_max;
    int total_words;
    int total_algo;
    int failed;
    int id;
    struct base * point;
    double times;
};

int count_char(char * data, char type){
    if (data[0] != '\0'){
	if (data[0] == type){
	    return 1 + count_char(data+1, type);
	}
	return count_char(data+1, type);
    }
    return 0;
}

int find_last(char * data, char type){
    int hold = -1;
    if (data[0] != '\0'){
	hold = find_last(data+1, type);
	if (hold == -1 && data[0] == type){
	    return 1;
	}
	if (hold != -1){
	    return hold + 1;
	}
    }
    return -1;
}

void * hashing(void * arg){
    struct thd * thread = (struct thd *) arg;
    struct base * pnt = thread->point;
    struct crypt_data hasher;
    clock_t time_[2];
    time_[0] = clock();
    char buf[BUF] = {'\0'};
    //write(1, "ss\n", 3);

    int go_on = 1;
    int cur = -1;
    int found = 0;
    int ds = 0;
    char * c_r;

    while(go_on){
	pthread_mutex_lock(pnt->mutex);
	if (pnt->done < pnt->hash_size){
	    cur = pnt->done++;
	    //printf("Amount is :%i\n", cur);
	} else {
	    cur = -1;
	    go_on = 0;
	}
	pthread_mutex_unlock(pnt->mutex);

	if (cur != -1 && pnt->hash_[cur] != NULL){
	    found = 0;
	    //write(pnt->output, "1\n\0", 3);
	    if (pnt->hash_[cur] != NULL){
		if (verbose){
		    fprintf(stderr, "thread  %i: cracking %s%s\n", thread->id, pnt->hash_[cur][0], pnt->hash_[cur][1]);
		}
		ds = 0;
		for (int i = 0; i < pnt->dic_size && !found; i++){
		    if (pnt->dic_[i] != NULL){
			ds = 0;
			memset(&hasher, 0, sizeof(struct crypt_data));
			c_r = crypt_r(pnt->dic_[i], pnt->hash_[cur][0], &hasher);
			sprintf(buf, "%s%s", pnt->hash_[cur][0], pnt->hash_[cur][1]);

			if (strcmp(buf, c_r) == 0){
			//if (strcmp(c_r+find_last(c_r, '$'), pnt->hash_[cur][1]) == 0){
			    //printf("A Match\n");
			    //printf("%s\n", c_r);
			    found = 1;
			    thread->total_algo+=1;
			    sprintf(buf, "cracked  %s  %s\n", pnt->dic_[i], c_r);
			    write(pnt->output, buf, strlen(buf) * sizeof(char));
			}
			//printf("%s\n", c_r);
			thread->total_words +=1;
		    }
		}
		{
		    if (!found){
			sprintf(buf, "*** failed to crack  %s%s\n", pnt->hash_[cur][0], pnt->hash_[cur][1]);
			write(pnt->output, buf, strlen(buf) * sizeof(char));
			thread->total_algo+=1;
			thread->failed+=1;
		    }
		    {
			{

			    if (c_r[0] != '$'){
				thread->des+=1;
			    } else {
				switch(c_r[1]){
				    case '3':
					thread->nt+=1;
					break;
				    case '1':
					thread->md5+=1;
					break;
				    case '5':
					thread->sha256+=1;
					break;
				    case '6':
					thread->sha512+=1;
					break;
				    case 'y':
					thread->yescrypt+=1;
					break;
				    case 'g':
					thread->gost_yescrypt+=1;
					break;
				    case '2':
					thread->bcrypt+=1;
					break;
				}
			    }
			}
		    }
		}
		
	    }
	}
    }
    time_[1] = clock();

    thread->times = (double) (time_[1] - time_[0]) / MICROSECONDS_PER_SECOND;
}






void free_hash(char *** hash, int size){
    if (hash){
	for (int i = 0; i <= size; i++){
	    if(hash[i] != NULL){
		if (hash[i][1] != NULL){
		    free(hash[i][1]);
		}
		if (hash[i][0] != NULL){
		    free(hash[i][0]);
		}
		free(hash[i]);
	    }
	}
	free(hash);
    }    
}

void free_text(char ** text, int size){
    if (text){
	for(int i = 0; i< size; i++){
	    if (text[i]){
		free(text[i]);
	    }
	}
	free(text);
    }
}

int main(int argc, char ** argv){
    int thrds = 1;
    char * temp_store = NULL;

    int hash_file = -1;
    char * hash_file_name = NULL;
    char *** hash_ = NULL;
    //char ** hashed= NULL;
    int hash_len = 0;
    int hash_len2 = 0;

    int text_file = 1;
    char * text_file_name = NULL;
    char ** text_ = NULL;
    int text_len = 0;

    int out_put = 1;

    mode_t old_mode;
    struct stat fstat;
    ssize_t read_;

    struct base main_info;
    struct thd * threads_;
    struct thd totals = {0};
    pthread_t * t_ = NULL;
    pthread_mutex_t mutex;
    clock_t time_[2];

    {
	int opt;
	while ((opt = getopt(argc, argv, OPTIONS)) != -1){
	    switch (opt){
		case 'i':
		    hash_file = open(optarg, O_RDONLY);
		    hash_file_name = optarg;
		    if (hash_file < 0){
			fprintf(stderr, "failed to open input file %s\n", optarg);
			exit(EXIT_FAILURE);
		    }
		    break;
		case 'o':
		    old_mode = umask(0);
		    out_put = open(optarg, O_WRONLY | O_TRUNC | O_CREAT,
			    S_IRUSR | S_IWUSR | S_IXUSR | S_IRGRP | S_IROTH);
		    umask(old_mode);
		    if (out_put < 0){
			fprintf(stderr, "failed to open output file %s\n", optarg);
			exit(EXIT_FAILURE);
		    }
		    break;
		case 'd':
		    text_file = open(optarg, O_RDONLY);
		    text_file_name = optarg;
		    if (text_file < 0){
			fprintf(stderr, "failed to open dictionary file %s\n", optarg);
			exit(EXIT_FAILURE);
		    }
		    break;
		case 't':
		    thrds = atol(optarg);
		    if (!(thrds >= 1 && thrds <= 24)){
			fprintf(stderr, "invalid thread count %i\n", thrds);
			exit(EXIT_FAILURE);
		    }
		    break;
		case 'v':
		    verbose++;
		    if (verbose > 2){
			fprintf(stderr, "78 option: v\n");
		    }
		    break;
		case 'h':
		    fprintf(stderr, "help text\n");
		    fprintf(stderr, "\t%s ...\n", argv[0]);
		    fprintf(stderr, "\tOptions: %s\n", OPTIONS);
		    fprintf(stderr, "\t\t-i file\thash file name (required)\n");
		    fprintf(stderr, "\t\t-o file\toutput file name (default stdout)\n");
		    fprintf(stderr, "\t\t-d file\tdictionary file name (default stdout)\n");
		    fprintf(stderr, "\t\t-t #\tnumber of threads to create (default 1)\n");
		    fprintf(stderr, "\t\t-v\tenable verbose mode\n");
		    fprintf(stderr, "\t\t-h\thelpful text\n");
		    exit(EXIT_SUCCESS);
		    break;
		case 'n':
		    nice_ = 1;
		    nice(NICE_VALUE);
		    break;
	    }
	}
	if (text_file < 2){
	    fprintf(stderr, "must give name for dictionary input with -d filename\n");
	    exit(EXIT_FAILURE);
	}
	if (hash_file < 0){
	    fprintf(stderr, "must give name for hashed password input file with -i filename\n");
	    exit(EXIT_FAILURE);
	}
    }

    stat(text_file_name, &fstat);
    temp_store = realloc(temp_store, fstat.st_size + 1);
    read_ = read(text_file, temp_store, fstat.st_size);
    //fprintf(stdout, "Bytes read : %li\n", read_);
    temp_store[read_] = '\0';
    //fprintf(stdout, "%s\n", temp_store);

    {
	int count = count_char(temp_store, '\n');
	//printf("the size is %i\n", count);
	text_ = realloc(text_, sizeof(char *) * (count + 2));
	char * point = strtok(temp_store, "\n");
	for (int i=0; point != NULL; i++){
	    //fprintf(stdout, "%s\n", point);
	    text_[i] = realloc(text_[i], strlen(point) +1 );
	    strncpy(text_[i], point, strlen(point) + 1);
	    //fprintf(stdout, "copied %s\n", text_[i]);
	    point = strtok(NULL, "\n");
	}
	text_[count+1] = NULL;
	text_len = count+1;
    }

    stat(hash_file_name, &fstat);
    temp_store = realloc(temp_store, fstat.st_size + 1);
    read_ = read(hash_file, temp_store, fstat.st_size);
    temp_store[read_] = '\0';
    {
	int lines = count_char(temp_store, '\n');
	//printf("the amount of lines is %i\n", lines);
	hash_ = (char ***) calloc(sizeof(char **) * (lines + 2), sizeof(char **));
	hash_[lines+1] = NULL;
	hash_len = lines+1;
	char * point1 = NULL;
	point1 = strtok(temp_store, "\n");
	for (int i=0; point1 != NULL; i++){
	    lines = find_last(point1, '$');
	    if (lines == -1 && point1[0] == '\0'){
		hash_[i] = NULL;
	    } else {
		if (lines == -1){
		    lines = 0;
		}
		//printf("the error occurs at %i\n", i);
		hash_[i] = NULL;
		hash_[i] = (char **)realloc(hash_[i], sizeof(char *) * 2);
		//hash_[i][0] = realloc(hash_[i][0], sizeof(char) * (lines+1));
		hash_[i][0] = NULL;
		hash_[i][1] = NULL;
		if (lines == 0){
		    hash_[i][0] = (char *) realloc(hash_[i][0], sizeof(char) * 10);
		} else {
		    if (point1[1] == '2'){
			lines+=22;
		    }
		    hash_[i][0] = (char *) realloc(hash_[i][0], sizeof(char) * (lines+1));
		}
		if (lines != 0){
		    strncpy(hash_[i][0], point1, sizeof(char) * (lines));
		} else {
		    strncpy(hash_[i][0], point1, sizeof(char) * 2);
		    //printf("The updated is %s\n", hash_[i][0]);
		}
		hash_[i][1] = realloc(hash_[i][1], (strlen(point1) - lines) + 1 );
		if (lines != 0){
		    strncpy(hash_[i][1], point1+lines, (strlen(point1) - lines));
		} else {
		    strncpy(hash_[i][1], point1+2, strlen(point1) -1);
		}
		//fprintf(stdout, "The one %s\n", hash_[i][0]);
		//fprintf(stdout, "The two  %s\n", hash_[i][1]);
		hash_len2 = i;

	    }
	    point1 = strtok(NULL, "\n");		
	}
    }

    //printf("hash %s\n", hash_file_name);
    //printf("test %s\n", text_file_name);

    main_info.dic_size = text_len;
    main_info.dic_ = text_;
    main_info.hash_size = hash_len;
    main_info.hash_ = hash_;
    main_info.done  = 0;
    main_info.output = out_put;

    if (pthread_mutex_init(&mutex, NULL) != 0){
	fprintf(stderr, "Unable to create mutex\n");
	exit(EXIT_FAILURE);
    }
    main_info.mutex = &mutex;

    threads_ = calloc(thrds, sizeof(struct thd));
    t_ = realloc(t_, sizeof(pthread_t) * thrds);

    for (int i=0; i < thrds; i++){
	threads_[i].point = &main_info;
	threads_[i].id = i;
	pthread_create(&t_[i], NULL, hashing, (void *) &threads_[i]);
    }
    time_[0] = clock();

    for (int i = 0; i < thrds; i++){
	pthread_join(t_[i], NULL);
    }
    time_[1] = clock();

    temp_store = realloc(temp_store, 2 * BUF);
    for (int i = 0; i < thrds; i++){
	sprintf(temp_store, "thread:  %i\t%.2lf sec\t\tDES:\t%i\t\tNT:\t%i\t\tMD5:\t%i\t\tSHA256:\t%i\t\tSHA512:\t%i\t\tYESCRYPT:\t%i\tGOST_YESCRYPT:\t%i\t\tBCRYPT:\t%i  total:\t%i  failed:\t%i\n",
		threads_[i].id, threads_[i].times, threads_[i].des, threads_[i].nt, threads_[i].md5, threads_[i].sha256, threads_[i].sha512, threads_[i].yescrypt,
		threads_[i].gost_yescrypt, threads_[i].bcrypt, threads_[i].total_algo, threads_[i].failed);
	write(out_put, temp_store, strlen(temp_store));
	totals.times += threads_[i].times;
	totals.des += threads_[i].des;
	totals.nt += threads_[i].nt;
	totals.md5 += threads_[i].md5;
	totals.sha256 += threads_[i].sha256;
	totals.sha512 += threads_[i].sha512;
	totals.yescrypt += threads_[i].yescrypt;
	totals.bcrypt += threads_[i].bcrypt;
	totals.total_algo += threads_[i].total_algo;
	totals.failed += threads_[i].failed;
    }
    totals.times = (double) (time_[1] - time_[0]) / MICROSECONDS_PER_SECOND;

    sprintf(temp_store, "total:  %i\t%.2lf sec\t\tDES:\t%i\t\tNT:\t%i\t\tMD5:\t%i\t\tSHA256:\t%i\t\tSHA512:\t%i\t\tYESCRYPT:\t%i\tGOST_YESCRYPT:\t%i\t\tBCRYPT:\t%i  total:\t%i  failed:\t%i\n",
	thrds, totals.times, totals.des, totals.nt, totals.md5, totals.sha256, totals.sha512, totals.yescrypt,
	totals.gost_yescrypt, totals.bcrypt, totals.total_algo, totals.failed);
    write(out_put, temp_store, strlen(temp_store));


    pthread_mutex_destroy(&mutex);

    if (text_file > -1){
	close(text_file);
    }
    if (hash_file > -1){
	close(hash_file);
    }

    free_hash(hash_, hash_len2);
    free_text(text_, text_len);
    free(threads_);
    free(t_);
    free(temp_store);

    if (out_put != 1){
	close(out_put);
    }

    return EXIT_SUCCESS;
}
