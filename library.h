typedef struct n{
    int id;
    struct n **links;
} Node;


int get_number_nodes(char *filename);
int get_links_nodes(char *filename);
int get_start_nodes(char *filename);
int get_end_nodes(char *filename);

Node** init_node( char *filename );
