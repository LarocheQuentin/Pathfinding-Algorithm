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
	if(file == NULL) // check if the file is empty
        return -1; // if so return -1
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
    if(file == NULL)// check if the file is empty
        return -1; // if so return -1
   while (fscanf(file, "%s", buffer) == 1) { // read word by word and stock it
        if (strcmp(buffer, "#start") == 0) { // locate where the word == #start  
            if (fscanf(file, "%d", &start) == EOF){ // read number after word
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
    if(file == NULL) // check if the file is empty
        return -1; // if so return -1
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

void add_link(Node *node_1, Node *node_2){ // create 2 tmp nodes
    int i = 0; 
    while(node_1->links[i] != NULL) // check if links has a value
        i++; // pass to the other neighbor
    node_1->links[i] = node_2; // stores neighbor_2 in 1st free postion
}

void link_nodes(Node **graph, int number_nodes, int node_1, int node_2){
    if(node_1 < 1 || node_1 > number_nodes // node1 must 1 <node1 < number_nodes
        || node_2 < 1 || node_2 > number_nodes //  1 <node2 <number_nodes
        || node_1 == node_2) // node1 != node2 so cannot be equal
        return;
    add_link(graph[node_1 - 1], graph[node_2 - 1]); // add node_2 to node_1
    add_link(graph[node_2 - 1], graph[node_1 - 1]); // add node_1 to node_2
}

int load_links(Node **graph, int number_nodes, const char *filename){
    FILE *file = fopen(filename, "r"); // open the file that we chose
    if(file == NULL) // check if the file is empty
        return -1; // if so return -1

    char buffer[256]; // array that  stores the line  we will read
    int node_1, node_2; // variable that stores the value  we will contain

    while(fscanf(file, "%255s", buffer) == 1){ // read word by word and stock it
        if(strcmp(buffer, "#links") == 0){ // locate where the word == #links
            while(fscanf(file, "%d-%d", &node_1, &node_2) == 2) //read numbers
                link_nodes(graph, number_nodes, node_1, node_2); // link nodes
            break; // break the while loop after reading all links
        }
    }
    fclose(file);// close the file
    return 0;// return 0 to indicate success
}

void free_graph(Node **graph){ // free the graph
    if(graph == NULL) // check if graph is NULL
        return; // if so return
    for(int i = 0; graph[i] != NULL; i++){ // read the entire graph 
        free(graph[i]->links); // free all links in graph
        free(graph[i]); // free all elmt in graph
    }
    free(graph); // free the graph
}

Node *create_node(int id, int number_nodes){ // make a node
    Node *node = malloc(sizeof(Node));// allocate the memory for a node
    if (node == NULL) // check allocation
        return NULL;
    node->id = id; // assign node id
    node->visited = 0; // not visited yet
    node->parent = NULL; // no parent yet
    node->links = calloc(number_nodes + 1, sizeof(Node *)); // allocate the next
    if (node->links == NULL){ // check allocation
        free(node);
        return NULL;
    }
    return node; // return an array full of node
}

 Node **init_node(char *filename){ // 
    int number_nodes = get_number_nodes(filename); // get total number nodes
    if(number_nodes <= 0) // check if node exists ?
        return NULL;
    Node **graph = calloc(number_nodes + 1, sizeof(Node *)); // allocate memo
    if(graph == NULL) // check allocation
        return NULL;

    for(int i = 0; i < number_nodes; i++){ // read from 0 to number_nodes
        graph[i] = create_node(i +1, number_nodes); // create node times i
        if (graph[i] == NULL){ // if fails, free
            free_graph(graph);
            return NULL;
        }
    }
    if(load_links(graph, number_nodes, filename) != 0){ // load edges from file
        free_graph(graph); // free graph if fail loading
        return NULL;
    }
    return graph; // return  fully intialized graph
}


void display_nodes(Node *start){ 
    if (start ==NULL){ // check if start == NULL
        return;
    }

    if (start->visited == 1){ // if we already visited start
        return;
    }

    start->visited = 1; // we put the mark then we recon which we passed
    

    for (int i =0; start->links[i]!= NULL; i++){ // read all the links
        display_nodes(start->links[i]); // visit recursivly each neighbor
    }
}


void reset_nodes(Node ** graph){ 
    for (int i=0; graph[i]!= NULL;i++){ // read the elmt graph
        graph[i]->visited = 0; // reset the setting to 0
        graph[i]->parent = NULL; // reset the setting to 0
    }
}

Node** get_unconnected_nodes(Node **nodes, int size, Node *head){
    if (nodes == NULL || head == NULL  || size <= 0) // check problems
        return NULL;
    reset_nodes(nodes); // reset the settings if not result = false
    display_nodes(head); // read the node of  graph

    Node **unconnected = calloc(size + 1, sizeof(Node * )); // allocate memory
    if (unconnected == NULL) // check allocation
        return NULL;
    int count = 0; 
    for (int i = 0; i < size; i++){ // read the node
        if (nodes[i]->visited == 0) // if not visited
            unconnected[count++] = nodes[i]; // store unconnected node
    }
    reset_nodes(nodes); // reset the settings
    return unconnected; // return the array
}

void add_neigbhors(Node *current, Node **tmp_array, int *end_tmp_array){
    //read the neighbors
    for (int i=0; current->links[i]!=NULL;i++){
            Node *neighbor = current->links[i]; // assign a name to the next 
            if (neighbor->visited ==0){ // if not visited
                neighbor->visited =1; // change and say visited
                neighbor->parent = current; // put the previous
                tmp_array[*end_tmp_array] = neighbor; //add to the array
                (*end_tmp_array)++; // pass to the other
            }
    }
}
void shortest_path(Node *start, Node *end, int number_nodes){
    Node **tmp_array = malloc(number_nodes*sizeof(Node *)); // alocate 
    int start_tmp_array = 0; // start of the queue
    int end_tmp_array = 0; // end of the queue
    start->visited =1; // put start as visited
    tmp_array[end_tmp_array] = start; // add start to tmp_array
    end_tmp_array ++; // pass the next
    while (start_tmp_array<end_tmp_array){ // while tmp_array is not empty
        Node *current = tmp_array[start_tmp_array]; // get next from tmp_array
        start_tmp_array++;
        if (current == end) // if end 
            break;
        add_neigbhors(current, tmp_array, &end_tmp_array);
        //process everyone
        }
    
    free(tmp_array); // free
}

void print_path(Node *end){ // print
    if (end == NULL) // if nothing
        return;
    if (end->parent != NULL) // if arrives
        print_path(end->parent); // call the function
    printf("%d ", end->id);// print id 
    
}

int error_file(char *filename){ // check if file
    FILE *file = fopen(filename, "r"); // open file
    if(file == NULL) // check
        return FILE_NOT_FOUND; // if not return error
    fclose(file); // close file
    return 0; // everything went good
}

int no_section_start(char *filename){ // check if #start exist
    FILE *file = fopen(filename, "r"); // open file
    if(file == NULL) // if not 
        return FILE_NOT_FOUND; // return error
    char buffer[256]; // contains the line
    int has_start = 0; 
    while ((fscanf(file, "%255s", buffer) == 1)){ // read word by word and stock 
        if(strcmp(buffer, "#start") == 0) // find #start
                has_start = 1;  // if found, set has_start to 1
        }
    if(!has_start){ // if not found
        fclose(file); // close file
        return BAD_FILE_FORMAT; // return error
    }
    fclose(file); // close file
    return 0;// return 0 if everything is good
}

int no_section_end(char *filename){
    FILE *file = fopen(filename, "r"); // open file
    char buffer[256]; // contains the line
    if(file == NULL) // if not
        return FILE_NOT_FOUND; // return error
    int has_end = 0; // initialize has_end to 0
    while ((fscanf(file, "%255s", buffer) == 1)){ // read word by word and stock
        if(strcmp(buffer, "#end") == 0) // find #end
                has_end = 1; // if found, set has_end to 1
    }
    if(!has_end){ // if not found
        fclose(file); // close file
        return BAD_FILE_FORMAT; // return error
    }
    fclose(file);// close file
    return 0;// return 0 if everything is good
}

int no_section_links(char *filename){ // check if #links exist
    FILE *file = fopen(filename, "r");// open file
    char buffer[256];// contains the line
    if(file == NULL)// if not
        return FILE_NOT_FOUND;// return error
    int has_links = 0;// initialize has_links to 0
    while ((fscanf(file, "%255s", buffer) == 1)){// read word by word and stock
        if(strcmp(buffer, "#links") == 0) // find #links
                has_links = 1;// if found, set has_links to 1
    }
    if(!has_links){// if not found
        fclose(file);// close file
        return BAD_FILE_FORMAT;// return error
    }
    fclose(file);// close file
    return 0;// return 0 if everything is good
}


int no_section_node(char *filename){ // check if #nodes exist
    FILE *file = fopen(filename, "r"); // open file
    char buffer[256]; // contains the line
    if(file == NULL) // if not
        return FILE_NOT_FOUND; // return error
    int has_nodes = 0; //
    while ((fscanf(file, "%255s", buffer) == 1)){ // read word by word and stock
        if(strcmp(buffer, "#nodes") == 0)// find #nodes
                has_nodes = 1; // if found, set has_nodes to 1
    }
    if(!has_nodes){ // if not found 
        fclose(file);// close file
        return BAD_FILE_FORMAT; // return error
    }
    fclose(file); // close file
    return 0; // return 0 if everything is good
}

int no_start_value(char *filename){ // check if #start has a value
    int value; // variable that stores the value  we will contain
    char buffer[256]; // array that  stores the line  we will read
    FILE *file = fopen(filename, "r"); // open the file that we chose
    if(file == NULL) // check if the file is empty
        return FILE_NOT_FOUND; // if so return -1
    int has_start_value = 0; // variable that checks if #start has a value
    while ((fscanf(file, "%255s", buffer) == 1)){ // read word by word and stock 
        if(strcmp(buffer, "#start") == 0){ // locate where the word == #start
            if(fscanf(file, "%d", &value) == 1) // read number after word
                has_start_value = 1; // if we read an int set to 1
        }
    }
    if(!has_start_value){ // if not found
        fclose(file); // close file
        return NO_START_NODE; // return error
    }
    fclose(file); // close file
    return 0; // return 0 if everything is good
}


int no_end_value(char *filename){ // check if #end has a value
    int value; // variable that stores the value  we will contain
    char buffer[256]; // array that  stores the line  we will read
    FILE *file = fopen(filename, "r"); // open the file that we chose
    if(file == NULL) // check if the file is empty
        return FILE_NOT_FOUND; // if so return -1
    int has_end_value = 0; // variable that checks if #end has a value
    while ((fscanf(file, "%255s", buffer) == 1)){ // read word by word and stock
        if(strcmp(buffer, "#end") == 0){ // locate where the word == #end
            if(fscanf(file, "%d", &value) == 1) // read number after word
                has_end_value = 1; // if we read an int set to 1
        }
    }
     if(!has_end_value){ // if not found
        fclose(file); // close file
        return NO_END_NODE; // return error
     }
    fclose(file);// close file
    return 0; // return 0 if everything is good
}


void print_error(int error){ // print error message based on error code
    switch(error){ // switch statement to handle different error codes
        case FILE_NOT_FOUND:  
        fprintf(stderr, "Erreur : FILE_NOT_FOUND\n"); break;
        case NO_START_NODE:   
        fprintf(stderr, "Erreur : NO_START_NODE\n"); break;
        case NO_END_NODE:     
        fprintf(stderr, "Erreur : NO_END_NODE\n"); break;
        case BAD_FILE_FORMAT: 
        fprintf(stderr, "Erreur : BAD_FILE_FORMAT\n"); break;
    }
}