#include <stdio.h>
#include <string.h>
#include "library.h"

int main(int argc ,char *argv[]){
  /*  int number_nodes = get_number_nodes( argv[1]);
    printf("nodes: %d\n",number_nodes);
    int links_nodes = get_links_nodes(argv[1]);
    printf("links: %d\n",links_nodes);
    int start = get_start_nodes(argv[1]);
    printf("start: %d\n",start);
    int end = get_end_nodes(argv[1]);
    printf("end: %d\n",end);
    
    Node **graph = init_node(argv[1]);
 */   
node **graph = init_node("labyrinth.txt");

for (int i = 0; graph[i] != NULL; i++) {
        printf("Noeud %d ->", graph[i]->id);
        for (int j = 0; graph[i]->links[j] != NULL; j++)
            printf(" %d", graph[i]->links[j]->id);
        printf("\n");
    }

    return 0;
}
