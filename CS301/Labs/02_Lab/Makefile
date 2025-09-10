FLAGS = -Wall -Wextra -Wshadow -Wunreachable-code -Wredundant-decls \
	-Wmissing-declarations -Wold-style-definition \
	-Wmissing-prototypes -Wdeclaration-after-statement \
	-Wno-return-local-addr -Wunsafe-loop-optimizations \
	-Wuninitialized -Werror

COMPILE = gcc -g

PROG1 = caesar
PROG2 = xor

PROGS = ${PROG1} ${PROG2}

all: ${PROGS}	

${PROG1}: ${PROG1}.o
	${COMPILE} $^ ${FLAGS} -o $@

${PROG1}.o: ${PROG1}.c
	${COMPILE} $^ -c

${PROG2}: ${PROG2}.o
	${COMPILE} $^ ${FLAGS} -o $@

${PROG2}.o: ${PROG2}.c
	${COMPILE} $^ -c

clean:
	rm -f ${PROGS} *.o *~ *.exe \#*

tar:
	tar cvfa ${LOGNAME}-02-Lab.tar.gz *.c Makefile

BU:
	bash SAVE_WORK.sh
