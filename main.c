#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "library.h"

int main(int argc, char *argv[]){
    if(argc < 2){
        print_error(FILE_NOT_FOUND);
        return FILE_NOT_FOUND;
    }

    // 1. Validation du fichier (une seule fois, au début)
    int err = check_file(argv[1]);
    if(err != 0){
        print_error(err);
        return err;
    }

    // 2. Lecture des données
    int number_nodes = get_number_nodes(argv[1]);
    if(number_nodes <= 0){
        print_error(BAD_FILE_FORMAT);
        return BAD_FILE_FORMAT;
    }
    printf("nodes: %d\n", number_nodes);

    int links_nodes = get_links_nodes(argv[1]);
    printf("links: %d\n", links_nodes);

    int start = get_start_nodes(argv[1]);
    if(start < 1 || start > number_nodes){
        print_error(NO_START_NODE);
        return NO_START_NODE;
    }
    printf("start: %d\n", start);

    int end = get_end_nodes(argv[1]);
    if(end < 1 || end > number_nodes){
        print_error(NO_END_NODE);
        return NO_END_NODE;
    }
    printf("end: %d\n", end);

    // 3. Construction du graphe
    Node **graph = init_node(argv[1]);
    if(graph == NULL){
        print_error(BAD_FILE_FORMAT);
        return BAD_FILE_FORMAT;
    }

    // 4. Noeuds non connectés
    Node **unconnected = get_unconnected_nodes(graph, number_nodes, graph[start-1]);
    if(unconnected == NULL){
        free_graph(graph);
        return BAD_FILE_FORMAT;
    }
    printf("unconnected nodes:\n");
    for(int i = 0; unconnected[i] != NULL; i++)
        printf("%d ", unconnected[i]->id);

    // 5. Plus court chemin
    reset_nodes(graph);
    shortest_path(graph[start-1], graph[end-1], number_nodes);
    printf("\npathfinding:\n ");
    if(graph[end-1]->visited == 0)
        printf("no path");
    else
        print_path(graph[end-1]);
    printf("\n");

    // 6. Libération de la mémoire
    free(unconnected);
    free_graph(graph);
    return 0;
}
