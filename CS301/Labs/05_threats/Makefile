FLAGS = -Wall -Wextra -Wshadow -Wunreachable-code -Wredundant-decls \
	-Wmissing-declarations -Wold-style-definition \
	-Wmissing-prototypes -Wdeclaration-after-statement \
	-Wno-return-local-addr -Wunsafe-loop-optimizations \
	-Wuninitialized -Werror -Wno-unused-parameter

COMPILE = gcc -g 
INC = -lcrypt


PROGHEADER = thread_hash.h
PROG1 = thread_hash
PROGS = ${PROG1}

all: ${PROGS}	

${PROG1}: ${PROG1}.o
	${COMPILE} $^ ${FLAGS} -o $@ ${INC}

${PROG1}.o: ${PROG1}.c ${PROGHEADER}
	${COMPILE} ${PROG1}.c -c

clean:
	rm -f ${PROGS} *.o *~ *.exe \#*

tar:
	tar cvfa ${LOGNAME}-05-Lab.tar.gz *.c *.h Makefile

BU:
	bash SAVE_WORK.sh
