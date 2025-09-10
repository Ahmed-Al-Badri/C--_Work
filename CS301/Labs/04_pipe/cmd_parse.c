/// rchaney@pdx.edu

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/param.h>

#include "cmd_parse.h"

#define PROMPT_LEN 5000
#define HIS_LEN 15
char * HISTORY[HIS_LEN];
int his_count = 0;

int s = 0;

FILE * in_file;
FILE * out_file;

// I have this a global so that I don't have to pass it to every
// function where I might want to use it. Yes, I know global variables
// are frowned upon, but there are a couple useful uses for them.
// This is one.
unsigned short is_verbose = 0;

void control_ignore(int sig){
    //
}

int 
process_user_input_simple(void)
{
    char str[MAX_STR_LEN] = {'\0'};
    char cwd_[MAX_STR_LEN];
    char hos_[MAX_STR_LEN];
    char *ret_val = NULL;
    char *raw_cmd = NULL;
    cmd_list_t *cmd_list = NULL;
    int cmd_count = 0;
    char prompt[PROMPT_LEN] = {'\0'};

    

    if (signal(SIGINT, control_ignore) == SIG_ERR){
	perror("Unable to set SIGINT handler for main");
    }

    for ( ; ; ) {
        // Set up a cool user prompt.
        // test to see of stdout is a terminal device (a tty)
	


	getcwd(cwd_, MAX_STR_LEN);
	gethostname(hos_, MAX_STR_LEN);
        snprintf(prompt, PROMPT_LEN, " %s %s \n%s@%s # "
                , PROMPT_STR
		, cwd_
                //, current working directory
                , getenv("LOGNAME")
		, hos_
                //, fully qualified hostname
            );
	if (isatty(fileno(stdout))){
	    fputs(prompt, stdout);
	}
        memset(str, 0, MAX_STR_LEN);
        ret_val = fgets(str, MAX_STR_LEN, stdin);

        if (NULL == ret_val) {
            // end of input, a control-D was pressed.
            // Bust out of the input loop and go home.
            break;
        }

        // STOMP on the pesky trailing newline returned from fgets().
        if (str[strlen(str) - 1] == '\n') {
            // replace the newline with a NULL
            str[strlen(str) - 1] = '\0';
        }
        if (strlen(str) == 0) {
            // An empty command line.
            // Just jump back to the promt and fgets().
            // Don't start telling me I'm going to get cooties by
            // using continue.
            continue;
        }

        if (strcmp(str, BYE_CMD) == 0) {
            // Pickup your toys and go home. I just hope there are not
            // any memory leaks. ;-)
            break;
        }

        // I put the update of the history of command in here.

        // Basic commands are pipe delimited.
        // This is really for Stage 2.
        raw_cmd = strtok(str, PIPE_DELIM);

        cmd_list = (cmd_list_t *) calloc(1, sizeof(cmd_list_t));

        // This block should probably be put into its own function.
        cmd_count = 0;
        while (raw_cmd != NULL ) {
            cmd_t *cmd = (cmd_t *) calloc(1, sizeof(cmd_t));

            cmd->raw_cmd = strdup(raw_cmd);
            cmd->list_location = cmd_count++;

            if (cmd_list->head == NULL) {
                // An empty list.
                cmd_list->tail = cmd_list->head = cmd;
            }
            else {
                // Make this the last in the list of cmds
                cmd_list->tail->next = cmd;
                cmd_list->tail = cmd;
            }
            cmd_list->count++;

            // Get the next raw command.
            raw_cmd = strtok(NULL, PIPE_DELIM);
        }
        // Now that I have a linked list of the pipe delimited commands,
        // go through each individual command.
        parse_commands(cmd_list);

        // This is a really good place to call a function to exec the
        // the commands just parsed from the user's command line.
        exec_commands(cmd_list);

        // We (that includes you) need to free up all the stuff we just
        // allocated from the heap. That linked list of linked lists looks
        // like it will be nasty to free up, but just follow the memory.
        free_list(cmd_list);
        cmd_list = NULL;
    }

    return(EXIT_SUCCESS);
}

void 
simple_argv(int argc, char *argv[] )
{
    int opt;

    while ((opt = getopt(argc, argv, "hv")) != -1) {
        switch (opt) {
        case 'h':
            // help
            // Show something helpful
            fprintf(stdout, "You must be out of your Vulcan mind if you think\n"
                    "I'm going to put helpful things in here.\n\n");
            exit(EXIT_SUCCESS);
            break;
        case 'v':
            // verbose option to anything
            // I have this such that I can have -v on the command line multiple
            // time to increase the verbosity of the output.
            is_verbose++;
            if (is_verbose) {
                fprintf(stderr, "verbose: verbose option selected: %d\n"
                        , is_verbose);
            }
            break;
        case '?':
            fprintf(stderr, "*** Unknown option used, ignoring. ***\n");
            break;
        default:
            fprintf(stderr, "*** Oops, something strange happened <%c> ... ignoring ...***\n", opt);
            break;
        }
    }
}

void 
exec_commands( cmd_list_t *cmds ) 
{
    cmd_t *cmd = cmds->head;
    param_t * pars= NULL;
    pid_t pid;

    //for second part
    //
    int pipedes[2];
    int prevd = -1;
    
    if (1 == cmds->count) {
        if (!cmd->cmd) {
            // if it is an empty command, bail.
            return;
        }
        if (0 == strcmp(cmd->cmd, CD_CMD)) {
            if (0 == cmd->param_count) {
		char * home = getenv("HOME");
		if (home){
		    if (!chdir(home)){
			perror("cd home failed");
		    }
		} else {
		    perror("HOME getenv failed");
		}
                // Just a "cd" on the command line without a target directory
                // need to cd to the HOME directory.

                // Is there an environment variable, somewhere, that contains
                // the HOME directory that could be used as an argument to
                // the chdir() fucntion?
            }
            else {
                // try and cd to the target directory. It would be good to check
                // for errors here.
                if (0 == chdir(cmd->param_list->param)) {
                    // a happy chdir!  ;-)
                }
                else {
		    // no need to display that it does not exits, because yours does not
                    // a sad chdir.  :-(
                }
            }
        }
        else if (0 == strcmp(cmd->cmd, CWD_CMD)) {
            char str[MAXPATHLEN];

            // Fetch the Current Working Wirectory (CWD).
            // aka - get country western dancing
            getcwd(str, MAXPATHLEN); 
            printf(" " CWD_CMD ": %s\n", str);
        }
        else if (0 == strcmp(cmd->cmd, ECHO_CMD)) {
	    pars = cmd->param_list;
	    while (pars) {
		printf("%s ", pars->param);
		pars = pars->next;
	    }
	    pars = NULL;
	    printf("\n");
            // insert code here
            // insert code here
            // Is that an echo?
        }
        else if (0 == strcmp(cmd->cmd, HISTORY_CMD)) {
	    for (int i = 0; i < his_count; i++){
		printf("%d: %s\n", (i+1), HISTORY[i]);
	    }
            // display the history here
        }
        else {
	    pid = fork();
	    if (pid == 0) {
		//sigint
		signal(SIGINT, SIG_DFL);
		if (cmd->input_src == REDIRECT_FILE){
		    in_file = fopen(cmd->input_file_name, "r");
		    if (!in_file){
			fprintf(stderr, "unable to open input file: %s\n", cmd->input_file_name);
			exit(EXIT_FAILURE);
		    } else {
			dup2(fileno(in_file), STDIN_FILENO);
			fclose(in_file);
		    }
		}
		if (cmd->output_dest == REDIRECT_FILE) {
		    out_file = fopen(cmd->output_file_name, "w");
		    if (!out_file){
			fprintf(stderr, "unable to open file for writing: %s\n", cmd->output_file_name);
			exit(EXIT_FAILURE);
		    } else {
			dup2(fileno(out_file), STDOUT_FILENO);
			fclose(out_file);
		    }
		}

		char ** argv = calloc(cmd->param_count + 2, sizeof(char));
		argv[0] = cmd->cmd;
		int cur = 1;
		pars = cmd->param_list;
		while (pars){
		    argv[cur++] = pars->param;
		    pars = pars->next;
		}
		argv[cur] = NULL;
		pars = NULL;

		execvp(argv[0], argv);
		fprintf(stderr, "%s: command not found\n", argv[0]);
		if (argv){
		    free(argv);
		    argv = NULL;
		}
		exit(EXIT_FAILURE);
	    }
	    else if (pid < 0) {
		perror("forked failed");
	    } else {
		if (cmd->output_dest != BACKGROUND_PROC){
		    waitpid(pid, NULL, 0);
		}
	    }
            // A single command to create and exec
            // If you really do things correctly, you don't need a special call
            // for a single command, as distinguished from multiple commands.
        }
	if (his_count < HIS_LEN){
	    HISTORY[his_count++] = strdup(cmd->raw_cmd);
	} else {
	    if (HISTORY[0]){
		free(HISTORY[0]);
	    }
	    for (int x = 1; x < HIS_LEN; x++){
		HISTORY[x-1] = HISTORY[x];
	    }
	    HISTORY[HIS_LEN-1] = strdup(cmd->raw_cmd);
	}
    }
    else {
	while (cmd){
	    if (cmd->next){
		if (pipe(pipedes) == -1){
		    perror("piping failed");
		    exit(EXIT_FAILURE);
		}
	    }
	    pid = fork();

	    if (pid == 0){
		//sigint handler
		signal(SIGINT, SIG_DFL);
		if (prevd != -1) {
		    dup2(prevd, STDIN_FILENO);
		    close(prevd);
		}
		if (cmd->next){
		    dup2(pipedes[1], STDOUT_FILENO);
		    close(pipedes[1]);
		}

		if (cmd->input_src == REDIRECT_FILE) {
		    in_file = fopen(cmd->input_file_name, "r");
		    if (!in_file){
			fprintf(stderr, "unable to open file for reading :%s", cmd->input_file_name);
			exit(EXIT_FAILURE);
		    } else {
			dup2(fileno(in_file), STDIN_FILENO);
			fclose(in_file);
		    }
		}

		if (cmd->output_dest == REDIRECT_FILE){
		    out_file = fopen(cmd->output_file_name, "w");
		    if (!out_file){
			fprintf(stderr, "unable to open file for writing: %s", cmd->output_file_name);
			exit(EXIT_FAILURE);
		    } else {
			dup2(fileno(out_file), STDOUT_FILENO);
			fclose(out_file);
		    }
		}

		char **argv = calloc(cmd->param_count + 2, sizeof(char));
		argv[0] = cmd->cmd;
		s = 1;
		pars = cmd->param_list;
		while (pars) {
		    argv[s++] = pars->param;
		    pars = pars->next;
		}
		argv[s] = NULL;
		execvp(argv[0], argv);
		fprintf(stderr, "%s: command not found\n", argv[0]);
		if (argv){
		    free(argv);
		    argv = NULL;
		}
		exit(EXIT_FAILURE);	
	    } else if (pid < 0){
		perror("forking failed");
		exit(EXIT_FAILURE);
	    }

	    close(pipedes[1]);
	    if (prevd != -1){
		close(prevd);
	    }
	    prevd = pipedes[0];
	    cmd = cmd->next;

	    if (!cmd){
		waitpid(pid, NULL, 0);
	    }
	}
	while (wait(NULL) > 0);
        // Other things???
        // More than one command on the command line. Who'da thunk it!
        // This really falls into Stage 2.
    }
}

void
free_list(cmd_list_t *cmd_list)
{
    cmd_t * cmd = cmd_list->head;
    cmd_t * hold = NULL;
    while (cmd) {
	hold = cmd;
	cmd = cmd->next;
	free_cmd(hold);
    }
    if (cmd_list){
	free(cmd_list);
    }
    // Proof left to the student.
    // You thought I was going to do this for you! HA! You get
    // the enjoyment of doing it for yourself.
}

void
print_list(cmd_list_t *cmd_list)
{
    cmd_t *cmd = cmd_list->head;

    while (NULL != cmd) {
        print_cmd(cmd);
        cmd = cmd->next;
    }
}

void
free_cmd (cmd_t *cmd)
{
    if (cmd){
	if (cmd->raw_cmd){
	    free(cmd->raw_cmd);
	}
	if (cmd->cmd){
	    free(cmd->cmd);
	}
	param_t * par = cmd->param_list;
	param_t * hold = NULL;
	while (par){
	    hold = par;
	    par = par->next;
	    if (hold->param){
		free(hold->param);
	    }
	    free(hold);
	}
	if (cmd->output_file_name){
	    free(cmd->output_file_name);
	}
	if (cmd->input_file_name){
	    free(cmd->input_file_name);
	}
	free(cmd);
    }
    // Proof left to the student.
    // Yep, on yer own.
    // I beleive in you.
}

// Oooooo, this is nice. Show the fully parsed command line in a nice
// easy to read and digest format.
void
print_cmd(cmd_t *cmd)
{
    param_t *param = NULL;
    int pcount = 1;

    fprintf(stderr,"raw text: +%s+\n", cmd->raw_cmd);
    fprintf(stderr,"\tbase command: +%s+\n", cmd->cmd);
    fprintf(stderr,"\tparam count: %d\n", cmd->param_count);
    param = cmd->param_list;

    while (NULL != param) {
        fprintf(stderr,"\t\tparam %d: %s\n", pcount, param->param);
        param = param->next;
        pcount++;
    }

    fprintf(stderr,"\tinput source: %s\n"
            , (cmd->input_src == REDIRECT_FILE ? "redirect file" :
               (cmd->input_src == REDIRECT_PIPE ? "redirect pipe" : "redirect none")));
    fprintf(stderr,"\toutput dest:  %s\n"
            , (cmd->output_dest == REDIRECT_FILE ? "redirect file" :
               (cmd->output_dest == REDIRECT_PIPE ? "redirect pipe" : "redirect none")));
    fprintf(stderr,"\tinput file name:  %s\n"
            , (NULL == cmd->input_file_name ? "<na>" : cmd->input_file_name));
    fprintf(stderr,"\toutput file name: %s\n"
            , (NULL == cmd->output_file_name ? "<na>" : cmd->output_file_name));
    fprintf(stderr,"\tlocation in list of commands: %d\n", cmd->list_location);
    fprintf(stderr,"\n");
}

// Remember how I told you that use of alloca() is
// dangerous? You can trust me. I'm a professional.
// And, if you mention this in class, I'll deny it
// ever happened. What happens in stralloca stays in
// stralloca.
#define stralloca(_R,_S) {(_R) = alloca(strlen(_S) + 1); strcpy(_R,_S);}

void
parse_commands(cmd_list_t *cmd_list)
{
    cmd_t *cmd = cmd_list->head;
    char *arg;
    char *raw;

    while (cmd) {
        // Because I'm going to be calling strtok() on the string, which does
        // alter the string, I want to make a copy of it. That's why I strdup()
        // it.
        // Given that command lines should not be tooooo long, this might
        // be a reasonable place to try out alloca(), to replace the strdup()
        // used below. It would reduce heap fragmentation.
        //raw = strdup(cmd->raw_cmd);

        // Following my comments and trying out alloca() in here. I feel the rush
        // of excitement from the pending doom of alloca(), from a macro even.
        // It's like double exciting.
        stralloca(raw, cmd->raw_cmd);

        arg = strtok(raw, SPACE_DELIM);
        if (NULL == arg) {
            // The way I've done this is like ya'know way UGLY.
            // Please, look away.
            // If the first command from the command line is empty,
            // ignore it and move to the next command.
            // No need free with alloca memory.
            //free(raw);
            cmd = cmd->next;
            // I guess I could put everything below in an else block.
            continue;
        }
        // I put something in here to strip out the single quotes if
        // they are the first/last characters in arg.
        if (arg[0] == '\'') {
            arg++;
        }
        if (arg[strlen(arg) - 1] == '\'') {
            arg[strlen(arg) - 1] = '\0';
        }
        cmd->cmd = strdup(arg);
        // Initialize these to the default values.
        cmd->input_src = REDIRECT_NONE;
        cmd->output_dest = REDIRECT_NONE;

        while ((arg = strtok(NULL, SPACE_DELIM)) != NULL) {
            if (strcmp(arg, REDIR_IN) == 0) {
                // redirect stdin

                //
                // If the input_src is something other than REDIRECT_NONE, then
                // this is an improper command.
                //

                // If this is anything other than the FIRST cmd in the list,
                // then this is an error.

                cmd->input_file_name = strdup(strtok(NULL, SPACE_DELIM));
                cmd->input_src = REDIRECT_FILE;
            }
            else if (strcmp(arg, REDIR_OUT) == 0) {
                // redirect stdout
                       
                //
                // If the output_dest is something other than REDIRECT_NONE, then
                // this is an improper command.
                //

                // If this is anything other than the LAST cmd in the list,
                // then this is an error.

                cmd->output_file_name = strdup(strtok(NULL, SPACE_DELIM));
                cmd->output_dest = REDIRECT_FILE;
            }
            else {
                // add next param
                param_t *param = (param_t *) calloc(1, sizeof(param_t));
                param_t *cparam = cmd->param_list;

                cmd->param_count++;
                // Put something in here to strip out the single quotes if
                // they are the first/last characters in arg.
                if (arg[0] == '\'') {
                    arg++;
                }
                if (arg[strlen(arg) - 1] == '\'') {
                    arg[strlen(arg) - 1] = '\0';
                }
                param->param = strdup(arg);
                if (NULL == cparam) {
                    cmd->param_list = param;
                }
                else {
                    // I should put a tail pointer on this.
                    while (cparam->next != NULL) {
                        cparam = cparam->next;
                    }
                    cparam->next = param;
                }
            }
        }
        // This could overwite some bogus file redirection.
        if (cmd->list_location > 0) {
            cmd->input_src = REDIRECT_PIPE;
        }
        if (cmd->list_location < (cmd_list->count - 1)) {
            cmd->output_dest = REDIRECT_PIPE;
        }

        // No need free with alloca memory.
        //free(raw);
        cmd = cmd->next;
    }

    if (is_verbose > 0) {
        print_list(cmd_list);
    }
}
