#include "library.h"
#include <stdio.h>
#include <string.h>

int get_number_nodes(int argc ,char *argv[]){ // give the lenght of the graph
    
    FILE* file; // pointer to an opened file 
    char buffer[256]; // array of 256 chars to store the text we read
    int number; // integer to store a number read from the file
    
    file = fopen(argv[1], "r"); // open "file.txt" in read mode ("r")
    
    if(file == NULL){ // if fopen failed,return an error code
        printf("le fichier ne peut pas être trouvé ou ne peut être ouvert");
        return 1;
    }
    while (fscanf(file, "%s", buffer) == 1) { // Read the file word by word 
        
        if (strcmp(buffer, "#nodes") == 0) { // find if the word ==  #nodes
            
            if (fscanf(file, "%d", &number) == EOF){ // Read the int after nodes 
                printf("erreur de scanf");
                return -1;
            }
            printf("%s: %d\n",buffer + 1, number); // Print without the # 
            break;  /* Stop searching */
        }
    }
    fclose(file); /*Close the file*/
    return 0;
}

int get_links_nodes(int argc ,char *argv[]){ // give the links node of the graph

    FILE* file; //
    char buffer[256];// array that stores the line  we will read 
    char c; // variable that contains '-'
    int count=0; // variable that will count the '-'

	file = fopen(argv[1], "r"); // open the file that we choose 

	if(file == NULL){ // check if the file is empty
        return -1; // if so return -1
    }
    while (fscanf(file, "%s", buffer) == 1) { // read word by word and stock it

        if (strcmp(buffer, "#links") == 0) { // locate where the word == #links 

            do{ 
	            c = fgetc(file); // read the character

	           if ( c == '-') // we detect the links
                  count ++; // add 1 to the count

        	}while(c != EOF); // while we are not in the end of file

           }
        }
    printf("%s: %d\n",buffer + 1, count); // print the count 


    fclose(file); // close the file 
    return count; // everything went good
}

int get_start_nodes(int argc ,char *argv[]){ // give node where node == start

    FILE* file; //
    char buffer[256]; // array that  stores the line  we will read 
    int number; // variable that stores the value  we will contain

    file = fopen(argv[1], "r"); // open the file that we choose

    if(file == NULL){ // check if the file is empty
        return -1; // if so return -1
    }
   while (fscanf(file, "%s", buffer) == 1) { // read word by word and stock it

        if (strcmp(buffer, "#start") == 0) { // locate where the word == #start  
            
            if (fscanf(file, "%d", &number) == EOF){ // read number after word
                // if EOF
                printf("erreur de scanf"); // print error 
                return -1; 
            }
            printf("%s: %d\n",buffer + 1, number); // erase the # and print
            break; // allow us to get out of the while
        }
    }
    fclose(file); // close the file 
    return 0; // everything went good
}

int get_end_nodes(int argc ,char *argv[]){ // give the ending node of the graph

    FILE* file; //
    char buffer[256]; // array that  stores the line  we will read 
    int number; // variable that stores the value  we will contain

    file = fopen(argv[1], "r"); // open the file that we chose 

    if(file == NULL){ // check if the file is empty
        return -1; // if so return -1
    }
   while (fscanf(file, "%s", buffer) == 1) { // read word by word and stock it

        if (strcmp(buffer, "#end") == 0) { // locate where the word == #end

            if (fscanf(file, "%d", &number) == EOF){ // read number after word
                // if EOF
                printf("erreur de scanf"); // print error 
                return -1; 
            }
            printf("%s: %d\n",buffer + 1, number); // erase the # and print
            break; // allow us to get out of the while
        }
    }
    fclose(file); // close the file 
    return 0; // everything went good
}

