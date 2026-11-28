#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "library.h"

int main(int argc ,char *argv[]){
    int number_nodes = get_number_nodes( argv[1]);
    printf("nodes: %d\n",number_nodes);
    int links_nodes = get_links_nodes(argv[1]);
    printf("links: %d\n",links_nodes);
    int start = get_start_nodes(argv[1]);
    printf("start: %d\n",start);
    int end = get_end_nodes(argv[1]);
    printf("end: %d\n",end);
    
    Node **graph = init_node(argv[1]);
    
  

  if(graph == NULL)
      return 1;

  print_graph(graph);
  display_nodes(graph[start -  1]);
  Node **unconnected = get_unconnected_nodes(graph, number_nodes, graph[start - 1]);
  printf("unconnected nodes:\n");
  for (int i = 0; unconnected[i] != NULL; i++)
      printf("%d ",unconnected[i]->id);
  reset_nodes(graph);
  shortest_path(graph[start-1],graph[end-1],  number_nodes);
  printf("\n pathfinding: ");
  print_path(graph[end-1]);
  free(unconnected);
  
  free_graph(graph);
  return 0;
}
