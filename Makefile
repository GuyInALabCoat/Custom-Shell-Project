CC=gcc
CFLAGS=-g
FMT=indent

mysh: shell.c interpreter.c shellmemory.c sortlinkedlist.c executor.c \
		scheduler.c loader.c linkedlist.c pcb.c
		
	$(CC) $(CFLAGS) -c shell.c interpreter.c shellmemory.c \
					sortlinkedlist.c executor.c scheduler.c loader.c \
					linkedlist.c pcb.c
					
	$(CC) $(CFLAGS) -o mysh shell.o interpreter.o shellmemory.o \
					sortlinkedlist.o executor.o scheduler.o loader.o \
					linkedlist.o pcb.o

style: shell.c shell.h interpreter.c interpreter.h shellmemory.c \
		shellmemory.h sortlinkedlist.c sortlinkedlist.h executor.c \
		executor.h scheduler.c scheduler.h loader.c loader.h \
		linkedlist.c linkedlist.h pcb.c pcb.h
		
	$(FMT) $?

clean: 
	$(RM) mysh; $(RM) *.o; $(RM) *~

