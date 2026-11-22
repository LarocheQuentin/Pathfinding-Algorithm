#include "library.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int get_number_nodes(char *filename){ // give the lenght of the graph
    
    FILE* file; // pointer to an opened file 
    char buffer[256]; // array of 256 chars to store the text we read
    int number_nodes; // integer to store a number read from the file
    
    file = fopen(filename, "r"); // open "file.txt" in read mode ("r")
    
    if(file == NULL){ // if fopen failed,return an error code
        printf("le fichier ne peut pas être trouvé ou ne peut être ouvert");
        return -1;
    }
    while (fscanf(file, "%s", buffer) == 1) { // Read the file word by word 
        
        if (strcmp(buffer, "#nodes") == 0) { // find if the word ==  #nodes
            
            if (fscanf(file, "%d", &number_nodes) == EOF){ // Read the int
                printf("erreur de scanf");
                fclose(file);
                return -1;
            }
            fclose(file);
            return number_nodes;  /* Stop searching */
        }
    }
    fclose(file); /*Close the file*/
    return -1; // says there is a problem

}

int get_links_nodes(char *filename){ // give the links node of the graph

    FILE* file; //
    char buffer[256];// array that stores the line  we will read 
    char c; // variable that contains '-'
    int links_count=0; // variable that will count the '-'

	file = fopen(filename, "r"); // open the file that we choose 

	if(file == NULL){ // check if the file is empty
        return -1; // if so return -1
    }
    while (fscanf(file, "%s", buffer) == 1) { // read word by word and stock it

        if (strcmp(buffer, "#links") == 0) { // locate where the word == #links 

            do{ 
	            c = fgetc(file); // read the character

	           if ( c == '-') // we detect the links
                  links_count ++; // add 1 to the count

        	}while(c != EOF); // while we are not in the end of file

           }
        }
    

    fclose(file); // close the file 
    return links_count; // says there is a problem

}

int get_start_nodes(char *filename){ // give node where node == start

    FILE* file; //
    char buffer[256]; // array that  stores the line  we will read 
    int start; // variable that stores the value  we will contain

    file = fopen(filename, "r"); // open the file that we choose

    if(file == NULL){ // check if the file is empty
        return -1; // if so return -1
    }
   while (fscanf(file, "%s", buffer) == 1) { // read word by word and stock it

        if (strcmp(buffer, "#start") == 0) { // locate where the word == #start  
            
            if (fscanf(file, "%d", &start) == EOF){ // read number after word
                // if EOF
                printf("erreur de scanf"); // print error 
                fclose(file);
                return -1; 
            }
            fclose(file);
            return start; // allow us to get out of the while
        }
    }
    fclose(file); // close the file 
    return -1; // says there is a problem

}

int get_end_nodes(char *filename){ // give the ending node of the graph

    FILE* file; //
    char buffer[256]; // array that  stores the line  we will read 
    int end; // variable that stores the value  we will contain

    file = fopen(filename, "r"); // open the file that we chose 

    if(file == NULL){ // check if the file is empty
        return -1; // if so return -1
    }
   while (fscanf(file, "%s", buffer) == 1) { // read word by word and stock it

        if (strcmp(buffer, "#end") == 0) { // locate where the word == #end

            if (fscanf(file, "%d", &end) == EOF){ // read number after word
                // if EOF
                printf("erreur de scanf"); // print error 
                return -1; 
            }
            fclose(file);
            return end; // return end 
        }
    }
    fclose(file); // close the file 
    return -1; // says there is a problem
}

static void add_link(node *a, node *b){
    int i = 0;
    while(a->links[i] != NULL)
        i++;
    a->links[i] = b;
}

node** init_node(char *filename){
    int number_nodes = get_number_nodes(filename);
    if (number_nodes <= 0)
        return NULL;

    node **graph = malloc((number_nodes + 1) *sizeof(Node *));
    for(int i = 0; i < number_nodes; i++){
        graph[i] = malloc(sizeof(Node));
        graph[i]->id = i + 1;
        graph[i]->links = calloc(number_nodes + 1, sizeof(Node *));
    }
    graph[number_nodes] = NULL;

    FILE *file = fopen(filename, "r");
    if(file == NULL)
        return NULL;

    char buffer[256];
    int a, b;

    while (fscanf(file, "%s", buffer) == 1){
        if(strcmp(buffer, "#links") == 0){
            while(fscanf(file, "%d-%d", &a, &b) == 2){
                if(a < 1 || a > number_nodes || b < 1 || b > number_nodes)
                    continue;
                add_link(graph[a - 1], graph[b - 1]);
                add_link(graph[b - 1], graph[a - 1]);
            }
            break;
        }
    }
    fclose(file);
    return graph;
}