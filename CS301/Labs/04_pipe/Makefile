FLAGS = -Wall -Wextra -Wshadow -Wunreachable-code -Wredundant-decls \
	-Wmissing-declarations -Wold-style-definition \
	-Wmissing-prototypes -Wdeclaration-after-statement \
	-Wno-return-local-addr -Wunsafe-loop-optimizations \
	-Wuninitialized -Werror

COMPILE = gcc -g 
INC =


PROGHEADER = cmd_parse.h
PROG1 = psush
PROG2 = cmd_parse
PROGS = ${PROG1}

all: ${PROGS}	

${PROGS}: ${PROG1}.o ${PROG2}.o
	${COMPILE} $^ ${FLAGS} -o $@ ${INC}

${PROG1}.o: ${PROG1}.c ${PROGHEADER}
	${COMPILE} ${PROG1}.c -c

${PROG2}.o: ${PROG2}.c ${PROGHEADER}
	${COMPILE} ${PROG2}.c -c

clean:
	rm -f ${PROGS} *.o *~ *.exe \#*

tar:
	tar cvfa ${LOGNAME}-04-Lab.tar.gz *.c Makefile

BU:
	bash SAVE_WORK.sh
