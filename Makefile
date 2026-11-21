CC = gcc	#The compil tool to use
CFLAGS = -Wall -g	#Compil option
TARGET = pathfinding	#Executable name
SRCS = $(wildcard *.c)	#Source files

make:	#Create an executable
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) 

clean:	#Erase the current executable
	rm -f $(TARGET)
    
re: clean make	#Recompil while erasing the current executable