// struct for the nodes
typedef struct n{
    int id;
    int visited;
    struct n *parent;
    struct n **links;
} Node; 
// error codes
typedef enum{
    FILE_NOT_FOUND = 1,
    NO_START_NODE = 2,
    NO_END_NODE = 3,
    BAD_FILE_FORMAT = 4
} Error;

// declaration of the functions
int get_number_nodes(char *filename); 
int get_links_nodes(char *filename);
int get_start_nodes(char *filename);
int get_end_nodes(char *filename);

Node *create_node(int id, int number_nodes);
Node **init_node( char *filename );
void link_nodes(Node **graph, int number_nodes, int a, int b);
int load_links(Node **graph, int number_nodes, const char *filename);
void free_graph(Node **graph);

void display_nodes(Node *start);
void reset_nodes(Node ** graph);

void add_neigbhors(Node *current, Node **tmp_array, int *end_tmp_array);
Node **get_unconnected_nodes(Node **nodes, int size, Node *head);

void shortest_path(Node *start, Node *end, int number_nodes);
void print_path(Node *end);

int error_file(char *filename);
int no_section_start(char *filename);
int no_section_end(char *filename);
int no_section_links(char *filename);
int no_section_node(char *filename);
int no_start_value(char *filename);
int no_end_value(char *filename);
void print_error(int errror);