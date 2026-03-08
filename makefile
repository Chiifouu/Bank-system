OBJS    = main.o fonct.o
SOURCE  = main.c fonct.c
HEADER  = prot.h
OUT     = Trust
CC      = gcc
FLAGS	  = -g -c -Wall
LFLAGS  = 

all: $(OBJS)
	$(CC) -g $(OBJS) -o $(OUT) $(LFLAGS)

main.o: main.c
	$(CC) $(FLAGS) main.c 

fonct.o: fonct.c
	$(CC) $(FLAGS) fonct.c 


clean:
	rm -f $(OBJS) $(OUT)
