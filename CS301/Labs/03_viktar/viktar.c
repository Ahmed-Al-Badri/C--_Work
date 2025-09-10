//
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <stdint.h>
#include <md5.h>
#include <limits.h>
#include <string.h>
#include <pwd.h>
#include <grp.h>
#include <fcntl.h>
#include "viktar.h"

/*
#ifndef _VIKTAR_H
# define _VIKTAR_H
#endif // _VIKTAR_H
*/
#define HEADSIZE sizeof(viktar_header_t)
#define FOOTSIZE sizeof(viktar_footer_t)

#define VT VIKTAR_TAG
#define VTL strlen(VT)
#define VL VIKTAR_MAX_FILE_NAME_LEN

#define BUFFER 500
int verbose = 0;

int argc1;
char ** argv1 = NULL;
char * filename = NULL;

int finput = 0;
int fout = 1;

int tin = 0;
char * ts = NULL;

ssize_t by_r = 0;
viktar_header_t vh;
viktar_footer_t vf;

struct stat s_t;
struct timespec t_time[2];
struct passwd *pd = NULL;
struct group *gr = NULL;
time_t atime_t;
struct tm * loc_time = NULL;
mode_t old_mode;

MD5_CTX context;
uint8_t mt[MD5_DIGEST_LENGTH];
uint8_t mt1[MD5_DIGEST_LENGTH];

//
int do_steps = 0;
int fl_name = 0;
//

void nv(){    
    //if (do_steps == 3 || do_steps == 4){
    //}
    fprintf(stderr, "not a viktar file: \"%s\"\n", filename);
    //perror("exiting...");
    exit(EXIT_FAILURE);
}

int check_file(char name[]){
    if (optind == argc1){
	return 1;
    }
    for (int i = optind; i < argc1; i++){
	if (strcmp(name, argv1[i]) == 0){
	    i = argc1;
	    return 1;
	}
    }
    return 0;
}

void e_files(){
    old_mode = umask(0);
    while ( (by_r = read(finput, &vh, HEADSIZE)) == HEADSIZE){
	if (check_file(vh.viktar_name)){
	    //if (ts){
	    //	free(ts);
	    //}
	    ts = realloc(ts, vh.st_size);
	    //ts = (char *) calloc(vh.st_size, sizeof(char));
	    tin = open(vh.viktar_name, O_WRONLY | O_TRUNC | O_CREAT,
		vh.st_mode);
	    if (tin < 0){
		fprintf(stderr, "failed to open file to extract \"%s\"\n", vh.viktar_name);
		exit(EXIT_FAILURE);
	    }
	    if (read(finput, ts, vh.st_size) != vh.st_size){
	    	nv();
	    }
	    write(tin, ts, vh.st_size);

	    //for (; (by_r = read(tin, ts, vh.st_size)) > 0;){
		//write(tin, ts, by_r);
	    //}


	    if (read(finput, &vf, FOOTSIZE) != FOOTSIZE){
		nv();
	    }

	    MD5Init(&context);
	    MD5Update(&context, ts, vh.st_size);
	    MD5Final(mt, &context);

	    if (memcmp(mt, vf.md5sum_data, MD5_DIGEST_LENGTH) != 0){
		//fprintf(stderr,"MD5 values do not match\n");
	    }

	    close(tin);
	    t_time[0] = vh.st_atim;
	    t_time[1] = vh.st_mtim;

	    if (utimensat(AT_FDCWD, vh.viktar_name, t_time, 0) != 0){
		fprintf(stderr, "unable to set times for file \"%s\"\n", vh.viktar_name);
	    }
	}
    }
    umask(old_mode);
    if (!(by_r == 0 || by_r == HEADSIZE)){
	nv();
    }
}

void get_mode(char info[], mode_t mode){
    if (S_ISDIR(mode)){
	info[0] = 'd';
    } else {
	info[0] = '-';
    }
    info[1] = (mode & S_IRUSR) ? 'r' : '-';
    info[2] = (mode & S_IWUSR) ? 'w' : '-';
    info[3] = (mode & S_IXUSR) ? 'x' : '-';

    info[4] = (mode & S_IRGRP) ? 'r' : '-';
    info[5] = (mode & S_IWGRP) ? 'w' : '-';
    info[6] = (mode & S_IXGRP) ? 'x' : '-';

    info[7] = (mode & S_IROTH) ? 'r' : '-';
    info[8] = (mode & S_IWOTH) ? 'w' : '-';
    info[9] = (mode & S_IXOTH) ? 'x' : '-';

    info[10] = '\0';
}

void md5_str(const uint8_t  *md5_){
    for (int i = 0; i < MD5_DIGEST_LENGTH; ++i){
	printf("%02x", md5_[i]);
    }
}

void dis(int num){
    printf("Contents of viktar file: %s\n", filename);
    while ((by_r = read(finput, &vh, HEADSIZE)) == HEADSIZE){
	if (!lseek(finput, vh.st_size, SEEK_CUR)){
	    nv();
	}
	if (read(finput, &vf, FOOTSIZE) != FOOTSIZE){
	    nv();
	}

	printf("\tfile name: %s\n", vh.viktar_name);
	if (num){
	    ts = realloc(ts, 16);
	    get_mode(ts, vh.st_mode);
	    printf("\t\tmode:\t\t%s\n", ts);
	    pd = getpwuid(vh.st_uid);
	    printf("\t\tuser:\t\t%s\n", pd->pw_name);
	    gr = getgrgid(vh.st_gid);
	    printf("\t\tgroup:\t\t%s\n", gr->gr_name);
	    printf("\t\tsize:\t\t%zd\n", vh.st_size);
	    ts = realloc(ts, BUFFER);
	    atime_t = vh.st_mtim.tv_sec;
	    loc_time = localtime(&atime_t);
	    strftime(ts, BUFFER, "%Y-%m-%d %H:%M:%S %Z", loc_time);
	    printf("\t\tmtime:\t\t%s\n", ts);
	    atime_t = vh.st_atim.tv_sec;
	    loc_time = localtime(&atime_t);
	    strftime(ts, BUFFER, "%Y-%m-%d %H:%M:%S %Z", loc_time);
	    printf("\t\tatime:\t\t%s\n", ts);
	    printf("\t\tmd5 sum header:\t");
	    md5_str(vf.md5sum_header);
	    printf("\n\t\tmd5 sum data:\t");
	    md5_str(vf.md5sum_data);
	    printf("\n");
	    fflush(stdout);
	}
	fflush(stdout);
    }

    if (by_r != 0 && by_r != HEADSIZE){
	nv();
    }
}

int cmp_md5(char name[], uint8_t one[], uint8_t two[]){
    int retuns = 0;
    if ((memcmp(one, two, MD5_DIGEST_LENGTH)) != 0){
	retuns = 1;
	printf("\t*** %s MD5 does not match:\n", name);
    } else {
	printf("\t%s MD5 does match:\n", name);
    }
    printf("\t\tfound:\t");
    md5_str(one);
    printf("\n\t\tin file:\t");
    md5_str(two);
    printf("\n");

    return retuns;
}

void valid_MD5(){
    int cur = 1;
    int match = 0;
    while ((by_r = read(finput, &vh, HEADSIZE)) == HEADSIZE){
	ts = realloc(ts, vh.st_size);
	if (read(finput, ts, vh.st_size) != vh.st_size){
	    nv();
	}
	if (read(finput, &vf, FOOTSIZE) != FOOTSIZE){
	    nv();
	}
	MD5Init(&context);
	MD5Update(&context, ts, vh.st_size);
	MD5Final(mt1, &context);

	MD5Init(&context);
	ts = realloc(ts, HEADSIZE);
	memcpy(ts, &vh, HEADSIZE);
	MD5Update(&context, ts, HEADSIZE);
	MD5Final(mt, &context);
	
	printf("Validation for data member %d:\n", cur);
	match += cmp_md5("Header", mt, vf.md5sum_header);
	match += cmp_md5("Data", mt1, vf.md5sum_data);

	if (match){
	    printf("\t*** Validation failure:\t");
	} else {
	    printf("\tValidation success:\t");
	}
	printf("%s for member %d\n", filename, cur++);
	fflush(stdout);
	
    }

    if (by_r != 0 && by_r != HEADSIZE){
	nv();
    }
}

int main(int argc, char * argv[]){
    argc1 = argc;
    argv1 = argv;
    filename = (char *)calloc(1, sizeof(char));
    ts = (char *) calloc(1, sizeof(char));
    filename = realloc(filename, BUFFER);

    {
	int opt;
	while ((opt = getopt(argc, argv, OPTIONS)) != -1){
	    switch(opt){
		case 'x':
		    do_steps = 1;
		    break;
		case 'c':
		    do_steps = 2;
		    break;
		case 't':
		    do_steps = 3;
		    break;
		case 'T':
		    do_steps = 4;
		    break;
		case 'f':
		    filename = realloc(filename, BUFFER);
		    fl_name = 1;

		    if (!strncpy(filename, optarg, BUFFER)){
			perror("Unable to copy string");
			exit(EXIT_FAILURE);
		    }
		    break;
		case 'V':
		    do_steps = 5;
		    break;
		case 'h':
		    char path[200] = {'\0'};
		    if (!getcwd(path, sizeof path)){
			perror("getcwd failed");
			exit(EXIT_FAILURE);
		    }
		    printf("help text\n");
		    //printf("\tOptions: %s\n", argv[0]);
		    printf("\tOptions: %s\n", OPTIONS);
		    printf("\t\t-x\textract file/files from archive\n");
		    printf("\t\t-c\tcreate an archive file\n");
		    printf("\t\t-t\tdisplay a short table of contents of the archive file\n");
		    printf("\t\t-T\tdisplay a long table of contents of the archive file\n");
		    printf("\t\tOnly one of xctTV can be specified\n");
		    printf("\t\t-f filename\tuse filename as the archive file\n");
		    printf("\t\t-V\tvalidate the MD5 values in the viktar file\n");
		    printf("\t\t-v\tgive verbose diagnostic messages\n");
		    printf("\t\t-h\tdisplay this AMAZING help message\n");
		    exit(EXIT_SUCCESS);
		    break;
		case 'v':
		    verbose++;
		    fprintf(stderr, "verbose level: %d\n", verbose);
		    if (verbose > 2){
			fprintf(stderr, "\toption: %c\n", optopt);
		    }
		    break;
		default:
		    printf("oopsie - unrecognized command line option \"%c\"\n", optopt);
		    break;
	    }
	}
    }


    if (do_steps == 0){
	printf("no action supplied\n");
	printf("exiting without doing ANYTHING...\n");
	exit(EXIT_SUCCESS);
    }

    if (filename && fl_name == 1){
	if (do_steps == 2){
	    old_mode = umask(0);
	    fout = open(filename, O_WRONLY | O_TRUNC | O_CREAT,
			S_IRUSR | S_IWUSR | S_IXUSR | S_IRGRP | S_IROTH);
	    umask(old_mode);
	    if (fout < 0){
		fprintf(stderr, "failed to open output archive file %s\n", (filename));
		perror("exiting...");
		exit(EXIT_FAILURE);
	    }
	} else {
	    finput = open(filename, O_RDONLY);
	    if (do_steps == 3 || do_steps == 4){
		fprintf(stderr, "reading archive file: \"%s\"\n", filename);
	    }
	    if (finput < 0){
		fprintf(stderr, "failed to open input archive file %s\n", (filename));
		perror("exiting...");
		exit(EXIT_FAILURE);
	    }
	}
    } else {	

	strncpy(filename, "stdin", BUFFER);

	fprintf(stderr, "reading archive from %s\n", filename);
    }

    {
	if (do_steps == 2){
	    if (write(fout, VIKTAR_TAG, VTL) != VTL){
		perror("unable to write to file");
		exit(EXIT_FAILURE);
	    }
	    for (int i = optind; i < argc; i++){
		strncpy(vh.viktar_name, argv[i], VL);
		if (stat(argv[i], &s_t) < 0){
		    fprintf(stderr, "unable to open file %s\n", vh.viktar_name);
		    exit(EXIT_FAILURE);
		}
		vh.st_size = s_t.st_size;
		vh.st_mode = s_t.st_mode;
		vh.st_uid = s_t.st_uid;
		vh.st_gid = s_t.st_gid;

		vh.st_atim = s_t.st_atim;
		vh.st_mtim = s_t.st_mtim;

		MD5Init(&context);
		ts = realloc(ts, HEADSIZE);
		memcpy(ts, &vh, HEADSIZE);
		MD5Update(&context, ts, HEADSIZE);
		//MD5Update(&context, vh.viktar_name, strlen(vh.viktar_name));
		//MD5Update(&context, vh.st_size, sizeof vh.st_size);
		//MD5Update(&context, vh.st_mode, sizeof st_mode);
		MD5Final(vf.md5sum_header, &context);

		tin = open(argv[i], O_RDONLY);

		if (tin < 0){
		    fprintf(stderr, "unable to open input file %s\n", vh.viktar_name);
		    exit(EXIT_FAILURE);
		}
		if (write(fout, &vh, HEADSIZE) <= 0){
		    perror("unable to write");
		    exit(EXIT_FAILURE);
		}
		MD5Init(&context);
		ts = realloc(ts, vh.st_size);
		for (; (by_r = read(tin, ts, vh.st_size)) > 0;){
		    MD5Update(&context, ts, by_r);
		    write(fout, ts, by_r);
		}
		MD5Final(vf.md5sum_data, &context);
		
		if (write(fout, &vf, FOOTSIZE) <= 0){
		    perror("unable to write");
		    exit(EXIT_FAILURE);
		}
		close(tin);
	    }

	}
    }

    {
	if (fl_name == 0){
	    strncpy(filename, "stdin", BUFFER);
	} else {
	}
	if (do_steps == 1 || do_steps > 2){

	    ts = realloc(ts, VTL);
	    if (read(finput, ts, VTL) <= 0){
		nv();
	    }
	    if (strncmp(ts, VT, VTL) != 0){
		nv();
	    }
	    
	    if (do_steps == 1){
		e_files();
	    }
	    if (do_steps == 3 || do_steps == 4){
		dis(do_steps-3);
	    }

	    if (do_steps == 5){
		valid_MD5();
	    }
	}
    }

    
    if (filename != NULL){
	if (do_steps = 2){
	    close(fout);
	} else {
	    close(finput);
	}
	free(filename);
    }
    
    if (ts != NULL){
	free(ts);
    }

    return EXIT_SUCCESS;
}
