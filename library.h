typedef struct n{
    int id;
    int visited;
    struct n **links;
} Node; 

int get_number_nodes(char *filename);
int get_links_nodes(char *filename);
int get_start_nodes(char *filename);
int get_end_nodes(char *filename);

Node **init_node( char *filename );
void link_nodes(Node **graph, int number_nodes, int a, int b);
int load_links(Node **graph, int number_nodes, const char *filename);
void free_graph(Node **graph);
void print_graph(Node **graph);
void display_nodes(Node *start);
void reset_visited(Node ** graph);