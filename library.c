#include "library.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int get_number_nodes(char *filename){ // give the lenght of the graph
    
    FILE* file; // pointer to an opened file 
    char buffer[256]; // array of 256 chars to store the text we read
    int count_nodes = 0; // integer to store a number read from the file
    
    file = fopen(filename, "r"); // open "file.txt" in read mode ("r")
    
    if(file == NULL){ // if fopen failed,return an error code
        printf("le fichier ne peut pas être trouvé ou ne peut être ouvert");
        return -1;
    }
    
    while (fgets(buffer,sizeof(buffer), file ) != NULL) { // Read evry line
         buffer[strcspn(buffer,"\r\n")]='\0'; // vanish all the backline
        if  (strlen(buffer) > 0 && // check if line empty
            strchr(buffer, '#') == NULL && // if compose by '#'
            strchr(buffer,'-')==NULL) // or '-'
            {
                count_nodes++;// count 
            }
        }  
    fclose(file); /*Close the file*/
    return count_nodes; // return the number of count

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

void add_link(Node *neighbor_1, Node *neighbor_2){ // create 2 tmp nodes
    int i = 0; 
    while(neighbor_1->links[i] != NULL) // read elmt by elmt until the last
        i++; // pass to the other elmt
    neighbor_1->links[i] = neighbor_2; // 
}

void link_nodes(Node **graph, int number_nodes, int neighbor_1, int neighbor_2){
    if(neighbor_1 < 1 || neighbor_1 > number_nodes
        || neighbor_2 < 1 || neighbor_2 > number_nodes
        || neighbor_1 == neighbor_2)
        return;
    add_link(graph[neighbor_1 - 1], graph[neighbor_2 - 1]);
    add_link(graph[neighbor_2 - 1], graph[neighbor_1 - 1]);
}

int load_links(Node **graph, int number_nodes, const char *filename){
    FILE *file = fopen(filename, "r");
    if(file == NULL)
        return -1;

    char buffer[256];
    int neighbor_1, neighbor_2;

    while(fscanf(file, "%255s", buffer) == 1){
        if(strcmp(buffer, "#links") == 0){
            while(fscanf(file, "%d-%d", &neighbor_1, &neighbor_2) == 2)
                link_nodes(graph, number_nodes, neighbor_1, neighbor_2);
            break;
        }
    }
    fclose(file);
    return 0;
}

void free_graph(Node **graph){
    if(graph == NULL)
        return;
    for(int i = 0; graph[i] != NULL; i++){
        free(graph[i]->links);
        free(graph[i]);
    }
    free(graph);
}

void print_graph(Node **graph){
    if(graph == NULL)
        return;
    for(int i = 0; graph[i] != NULL; i++){
        printf("Node %d :", graph[i]->id);
        for(int j = 0; graph[i]->links[j] != NULL; j++)
            printf(" %d", graph[i]->links[j]->id);
        printf("\n");
    }
}

 Node **init_node(char *filename){
    int number_nodes = get_number_nodes(filename);
    if(number_nodes <= 0)
        return NULL;
    Node **graph = calloc(number_nodes + 1, sizeof(Node *));
    if(graph == NULL)
        return NULL;

    for(int i = 0; i < number_nodes; i++){
        graph[i] = malloc(sizeof(Node));
        if(graph[i] == NULL){
            free_graph(graph);
            return NULL;
        }
        graph[i]->id = i + 1;
        graph[i]->visited=0;
        graph[i]->parent= NULL;
        graph[i]->links = calloc(number_nodes + 1, sizeof(Node *));
        if(graph[i]->links == NULL){
            free(graph[i]);
            graph[i] = NULL;
            free_graph(graph);
            return NULL; 
        }
    }
    if(load_links(graph, number_nodes, filename) != 0){
        free_graph(graph);
        return NULL;
    }
    return graph;
}


void display_nodes(Node *start){
    if (start ==NULL){
        return;
    }

    if (start->visited == 1){
        return;
    }

    start->visited = 1;
    printf("%d\n", start->id);

    for (int i =0; start->links[i]!= NULL; i++){
        display_nodes(start->links[i]);
    }
}

void visited_nodes(Node *start){
    if (start ==NULL){
        return;
    }

    if (start->visited == 1){
        return;
    }

    start->visited = 1;

    for (int i =0; start->links[i]!= NULL; i++){
        visited_nodes(start->links[i]);
    }
}

void reset_nodes(Node ** graph){
    for (int i=0; graph[i]!= NULL;i++){
        graph[i]->visited = 0;
        graph[i]->parent = NULL;
    }
}

Node** get_unconnected_nodes(Node **nodes, int size, Node *head){
    if (nodes == NULL || head == NULL  || size <= 0)
        return NULL;

    reset_nodes(nodes);
    visited_nodes(head);

    Node **unconnected = calloc(size + 1, sizeof(Node * ));
    if (unconnected == NULL)
        return NULL;

    int count = 0;
    for (int i = 0; i < size; i++){
        if (nodes[i]->visited == 0)
            unconnected[count++] = nodes[i];
    }


    reset_nodes(nodes); 
    return unconnected;
}

void shortest_path(Node *start, Node *end, int number_nodes){
    Node **tmp_array = malloc(number_nodes*sizeof(Node *));
    int start_tmp_array = 0;
    int end_tmp_array = 0;
    start->visited =1;
    tmp_array[end_tmp_array] = start;
    end_tmp_array ++;
    while (start_tmp_array<end_tmp_array){
        Node *current = tmp_array[start_tmp_array];
        start_tmp_array++;
        if (current == end)
            break;
        for (int i=0; current->links[i]!=NULL;i++){
            Node *neighbor = current->links[i];
            if (neighbor->visited ==0){
                neighbor->visited =1;
                neighbor->parent = current;
                tmp_array[end_tmp_array] = neighbor;
                end_tmp_array++;
            

            }
        }
    }

    free(tmp_array);
}

void print_path(Node *end){
    if (end == NULL)
        return;
    if (end->parent != NULL)
        print_path(end->parent);
    printf("%d ", end->id);

}

int check_file(char *filename){
    FILE *file = fopen(filename, "r");
    if(file == NULL)
        return FILE_NOT_FOUND;
    char buffer[256];
    int has_nodes = 0, has_links = 0;
    int has_start = 0, has_end = 0;             
    int has_start_value = 0, has_end_value = 0;      
    int value;
    while(fscanf(file, "%255s", buffer) == 1){
        if(strcmp(buffer, "#nodes") == 0)
            has_nodes = 1;
        else if(strcmp(buffer, "#links") == 0)
            has_links = 1;
        else if(strcmp(buffer, "#start") == 0){
            has_start = 1;
            if(fscanf(file, "%d", &value) == 1)
                has_start_value = 1;
        }
        else if(strcmp(buffer, "#end") == 0){
            has_end = 1;
            if(fscanf(file, "%d", &value) == 1)
                has_end_value = 1;
        }
    }
    fclose(file);
    if(!has_nodes || !has_links || !has_start || !has_end)
        return BAD_FILE_FORMAT;
    if(!has_start_value)
        return NO_START_NODE;
    if(!has_end_value)
        return NO_END_NODE;
    return 0;
}

void print_error(int err){
    switch(err){
        case FILE_NOT_FOUND:  fprintf(stderr, "Erreur : FILE_NOT_FOUND\n"); break;
        case NO_START_NODE:   fprintf(stderr, "Erreur : NO_START_NODE\n"); break;
        case NO_END_NODE:     fprintf(stderr, "Erreur : NO_END_NODE\n"); break;
        case BAD_FILE_FORMAT: fprintf(stderr, "Erreur : BAD_FILE_FORMAT\n"); break;
    }
}