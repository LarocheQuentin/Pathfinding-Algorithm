typedef struct n{
    int id;
    struct n **links;
} Node; 

typedef Node node;

int get_number_nodes(char *filename);
int get_links_nodes(char *filename);
int get_start_nodes(char *filename);
int get_end_nodes(char *filename);

node **init_node( char *filename );
